#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"

#include <Jolt/Jolt.h>
#include <Jolt/Physics/Body/BodyID.h>
#include <Jolt/Physics/Collision/ObjectLayer.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/Collision/ContactListener.h>

namespace {
	class BodyInterface;
	class TempAllocatorImpl;
}

namespace Mega {

	namespace PhysicsLayers {
		constexpr JPH::ObjectLayer NonMoving = 0;
		constexpr JPH::ObjectLayer Moving = 1;
	}

	struct RaycastHit
	{
		Vector3 Position{};
		Vector3 Normal{};
		float Distance{};
		JPH::BodyID BodyID;
		void* UserData = nullptr;
	};

	class MEGA_API Physics3D
	{
	public:
		static bool Init();
		static void Cleanup();
		static bool IsInitialized();

		static int Update(float deltaTime, const std::function<void(float)>& beforeStep);

		static const Vector3& GetGravity();
		static void SetGravity(const Vector3& gravity);

		static float GetFixedTimeStep();
		static void SetFixedTimeStep(float seconds);

		static JPH::PhysicsSystem* GetPhysics();
		static JPH::BodyInterface* GetBodyInterface();

		static void AddActor(const JPH::BodyID& bodyID);
		static void RemoveActor(const JPH::BodyID& bodyID);

		static void SetSimulationEventCallback(JPH::ContactListener* listener);
		static bool Raycast(const Vector3& origin, const Vector3& direction, float maxDistance, RaycastHit& outHit);
		
		static uint GetGeneration();

	private:
		static JPH::PhysicsSystem* s_Physics;
		static JPH::TempAllocatorImpl* s_TempAllocator;
		static JPH::JobSystemThreadPool* s_JobSystem;
		static JPH::ContactListener* s_ContactListener;

		static Vector3 s_Gravity;
		static float s_FixedTimeStep;
		static float s_Accumulator;
		static uint s_Generation;
	};
}