#include "Physics3D.h"
#include "Physics/JoltHelpers.h"
#include "Core/Log.h"

#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/Body/Body.h>
#include <Jolt/Physics/Body/BodyInterface.h>
#include <Jolt/Physics/Body/BodyLock.h>
#include <Jolt/Physics/Collision/NarrowPhaseQuery.h>
#include <Jolt/Physics/Collision/RayCast.h>
#include <Jolt/Physics/Collision/CastResult.h>
#include <Jolt/Physics/Collision/ContactListener.h>
#include <Jolt/Physics/Collision/BroadPhase/BroadPhaseLayer.h>
#include <Jolt/Physics/Collision/ObjectLayer.h>

namespace {

	constexpr float k_DefaultFixedTimeStep = 1.0f / 60.0f;
	constexpr int k_MaxSubSteps = 8;
	constexpr JPH::uint k_MaxBodies = 65536;
	constexpr JPH::uint k_MaxBodyPairs = 65536;
	constexpr JPH::uint k_MaxContactConstraints = 10240;

	namespace BPLayers {
		const JPH::BroadPhaseLayer NonMoving(0);
		const JPH::BroadPhaseLayer Moving(1);
		constexpr JPH::uint Count = 2;
	}

	class BroadPhaseLayerInterfaceImpl final : public JPH::BroadPhaseLayerInterface 
	{
	public:
		JPH::uint GetNumBroadPhaseLayers() const override { return BPLayers::Count; }

		JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer layer) const override
		{
			return layer == Mega::PhysicsLayers::NonMoving ? BPLayers::NonMoving : BPLayers::Moving;
		}

#if defined (JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
		const char* GetBroadPhaseLayerName(JPH::BroadPhaseLayer layer) const override
		{
			return layer == BPLayers::NonMoving ? "NON_MOVING" : "MOVING";
		}
#endif
	};

	class ObjectLayerPairFilterImpl final : public JPH::ObjectLayerPairFilter
	{
	public:
		bool ShouldCollide(JPH::ObjectLayer a, JPH::ObjectLayer b) const override
		{
			return a == Mega::PhysicsLayers::Moving || b == Mega::PhysicsLayers::Moving;
		}
	};

	class ObjectVsBroadPhaseLayerFilterImpl final : public JPH::ObjectVsBroadPhaseLayerFilter
	{
	public:
		bool ShouldCollide(JPH::ObjectLayer objectLayer, JPH::BroadPhaseLayer broadPhaseLayer) const override
		{
			return objectLayer == Mega::PhysicsLayers::Moving || broadPhaseLayer == BPLayers::Moving;
		}
	};

	BroadPhaseLayerInterfaceImpl s_BPLayerInterface;
	ObjectLayerPairFilterImpl s_ObjectPairFilter;
	ObjectVsBroadPhaseLayerFilterImpl s_ObjectVsBPFilter;
}

JPH::PhysicsSystem*			Mega::Physics3D::s_Physics			= nullptr;
JPH::TempAllocatorImpl*		Mega::Physics3D::s_TempAllocator	= nullptr;
JPH::JobSystemThreadPool*	Mega::Physics3D::s_JobSystem		= nullptr;
JPH::ContactListener*		Mega::Physics3D::s_ContactListener = nullptr;

Vector3 Mega::Physics3D::s_Gravity{ 0.0f, -9.81f, 0.0f };
float Mega::Physics3D::s_FixedTimeStep = k_DefaultFixedTimeStep;
float Mega::Physics3D::s_Accumulator = 0.0f;
uint Mega::Physics3D::s_Generation = 0;

bool Mega::Physics3D::Init()
{
	if (s_Physics)
	{
		ME_CORE_WARN("Physics3D::Init() called while already initialized - ignoring");
		return true;
	}

	JPH::RegisterDefaultAllocator();
	JPH::Factory::sInstance = new JPH::Factory();
	JPH::RegisterTypes();

	s_TempAllocator = new JPH::TempAllocatorImpl(10 * 1024 * 1024);

	const uint hardwareThreads = static_cast<uint>(std::thread::hardware_concurrency());
	const uint workerThreads = static_cast<uint>(std::clamp(hardwareThreads > 1 ? hardwareThreads / 2 : 1u, 1u, 4u));

	s_JobSystem = new JPH::JobSystemThreadPool(JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers, static_cast<int>(workerThreads));
	s_Physics = new JPH::PhysicsSystem();
	s_Physics->Init(k_MaxBodies, 0, k_MaxBodyPairs, k_MaxContactConstraints, s_BPLayerInterface, s_ObjectVsBPFilter, s_ObjectPairFilter);
	s_Physics->SetGravity(ConvertToJoltVec3(s_Gravity));
	s_Physics->SetContactListener(s_ContactListener);

	s_Accumulator = 0.0f;
	++s_Generation;
	ME_CORE_INFO("Physics3D: Jolt Physics initialized successfully");
	return true;
}

void Mega::Physics3D::Cleanup()
{
	if (s_Physics)
	{
		s_Physics->SetContactListener(nullptr);
		delete s_Physics;
		s_Physics = nullptr;
	}

	delete s_JobSystem;
	s_JobSystem = nullptr;

	delete s_TempAllocator;
	s_TempAllocator = nullptr;

	if (JPH::Factory::sInstance)
	{
		JPH::UnregisterTypes();
		delete JPH::Factory::sInstance;
		JPH::Factory::sInstance = nullptr;
	}

	s_ContactListener = nullptr;
	s_Accumulator;
}

bool Mega::Physics3D::IsInitialized()
{
	return s_Physics != nullptr;
}

int Mega::Physics3D::Update(float deltaTime, const std::function<void(float)>& beforeStep)
{
	if (!s_Physics || !std::isfinite(deltaTime) || deltaTime <= 0.0f)
		return 0;

	const float fixedDt = s_FixedTimeStep;
	s_Accumulator += std::min(deltaTime, fixedDt * static_cast<float>(k_MaxSubSteps));
	
	int steps = 0;
	while (s_Accumulator >= fixedDt && steps < k_MaxSubSteps)
	{
		if (beforeStep)
			beforeStep(fixedDt);

		const JPH::EPhysicsUpdateError error = s_Physics->Update(s_FixedTimeStep, 1, s_TempAllocator, s_JobSystem);
		if (error != JPH::EPhysicsUpdateError::None)
			ME_CORE_ERROR("Physics3D: Jolt update warning {}", static_cast<uint>(error));

		s_Accumulator -= fixedDt;
		++steps;
	}

	s_Accumulator = std::min(s_Accumulator, fixedDt * static_cast<float>(k_MaxSubSteps));
	return steps;
}

const Vector3& Mega::Physics3D::GetGravity()
{
	return s_Gravity;
}

void Mega::Physics3D::SetGravity(const Vector3& gravity)
{
	s_Gravity = gravity;
	if (s_Physics)
		s_Physics->SetGravity(ConvertToJoltVec3(gravity));
}

float Mega::Physics3D::GetFixedTimeStep()
{
	return s_FixedTimeStep;
}

void Mega::Physics3D::SetFixedTimeStep(float seconds)
{
	if (std::isfinite(seconds))
		s_FixedTimeStep = std::clamp(seconds, 1.0f / 240.0f, 1.0f / 10.0f);
}

JPH::PhysicsSystem* Mega::Physics3D::GetPhysics()
{
	return s_Physics;
}

JPH::BodyInterface* Mega::Physics3D::GetBodyInterface()
{
	return s_Physics ? &s_Physics->GetBodyInterface() : nullptr;
}

void Mega::Physics3D::AddActor(const JPH::BodyID& bodyID)
{
	if (!s_Physics)
	{
		ME_CORE_ERROR("Physics3D::AddActor called before Physics3D::Init()");
		return;
	}
	if (!bodyID.IsInvalid() && !s_Physics->GetBodyInterface().IsAdded(bodyID))
		s_Physics->GetBodyInterface().AddBody(bodyID, JPH::EActivation::Activate);
}

void Mega::Physics3D::RemoveActor(const JPH::BodyID& bodyID)
{
	if (s_Physics && !bodyID.IsInvalid() && s_Physics->GetBodyInterface().IsAdded(bodyID))
		s_Physics->GetBodyInterface().RemoveBody(bodyID);
}

void Mega::Physics3D::SetSimulationEventCallback(JPH::ContactListener* listener)
{
	s_ContactListener = listener;
	if (s_Physics)
		s_Physics->SetContactListener(listener);
}

bool Mega::Physics3D::Raycast(const Vector3& origin, const Vector3& direction, float maxDistance, RaycastHit& outHit)
{
	outHit = RaycastHit{};

	if (!s_Physics || !(maxDistance > 0.0f) || !std::isfinite(maxDistance))
		return false;

	const JPH::Vec3 dir = ConvertToJoltVec3(direction);
	if (dir.LengthSq() < 1.0e-12f)
		return false;

	const JPH::RRayCast ray(ConvertToJoltRVec3(origin), dir.Normalized() * maxDistance);

	JPH::RayCastResult hit;
	if (!s_Physics->GetNarrowPhaseQuery().CastRay(ray, hit))
		return false;

	JPH::BodyLockRead lock(s_Physics->GetBodyLockInterface(), hit.mBodyID);
	if (!s_Physics->GetNarrowPhaseQuery().CastRay(ray, hit))
		return false;

	const JPH::RVec3 point = ray.GetPointOnRay(hit.mFraction);
	const JPH::Body& body = lock.GetBody();
	const JPH::Vec3 normal = body.GetWorldSpaceSurfaceNormal(hit.mSubShapeID2, point);

	outHit.Position = ConvertFromJoltRVec3(point);
	outHit.Normal = ConvertFromJoltVec3(normal);
	outHit.Distance = hit.mFraction * maxDistance;
	outHit.BodyID = hit.mBodyID;
	outHit.UserData = reinterpret_cast<void*>(static_cast<uintptr_t>(body.GetUserData()));
	return true;
}

uint Mega::Physics3D::GetGeneration()
{
	return s_Generation;
}
