#include "BoxCollider.h"
#include "Physics/Physics3D.h"
#include "Physics/JoltHelpers.h"
#include "Core/Log.h"

#include <Jolt/Physics/Body/Body.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Body/BodyInterface.h>
#include <Jolt/Physics/Body/BodyLock.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/RotatedTranslatedShape.h>

namespace {
	constexpr float k_MinExtent = 0.001f;
	constexpr float k_MinMass = 0.001f;

	Vector3 SanitizeSize(const Vector3& size)
	{
		return Vector3(std::max(std::abs(size.x), k_MinExtent), std::max(std::abs(size.y), k_MinExtent), std::max(std::abs(size.z), k_MinExtent));
	}

	JPH::Vec3 HalfExtent(const Vector3& size)
	{
		return JPH::Vec3(size.x * 0.5f, size.y * 0.5f, size.z * 0.5f);
	}

	Vector3 ComponentMultiply(const Vector3& a, const Vector3& b)
	{
		return { a.x * b.x, a.y * b.y, a.z * b.z };
	}

	bool SameVector(const Vector3& a, const Vector3& b)
	{
		return a.x == b.x && a.y == b.y && a.z == b.z;
	}

	JPH::Vec3 ToJoltVec3(const Vector3& vector)
	{
		return JPH::Vec3(vector.x, vector.y, vector.z);
	}
}

Mega::BoxCollider::~BoxCollider()
{
	Destroy();
}

bool Mega::BoxCollider::CreateBoxCollider(const TransformComponent& transform, const BoxColliderDesc& desc)
{
	if (!Physics3D::IsInitialized())
	{
		ME_CORE_ERROR("BoxCollider: Physics3D is not initialized");
		return false;
	}

	Destroy();

	const Vector3 size = SanitizeSize(ComponentMultiply(desc.Size, transform.Scale));
	const Vector3 offset = ComponentMultiply(desc.Position, transform.Scale);
	JPH::BoxShapeSettings boxSettings(HalfExtent(size), 0.0f);
	const auto boxResult = boxSettings.Create();
	if (boxResult.HasError())
	{
		ME_CORE_ERROR("BoxCollider: Jolt inner box shape creation failed: {}", boxResult.GetError());
		return false;
	}

	JPH::RotatedTranslatedShapeSettings shapeSettings(ToJoltVec3(offset), ConvertToJoltQuat(desc.Rotation), boxResult.Get().GetPtr());
	const auto shapeResult = shapeSettings.Create();
	if (shapeResult.HasError())
	{
		ME_CORE_ERROR("BoxCollider: Jolt box shape creation failed: {}", shapeResult.GetError());
		return false;
	}

	JPH::EMotionType motionType;
	switch (desc.BodyType)
	{
	case PhysicsBodyType::Static:
		motionType = JPH::EMotionType::Static;
		break;

	case PhysicsBodyType::Kinematic:
		motionType = JPH::EMotionType::Kinematic;
		break;

	case PhysicsBodyType::Dynamic:
		motionType = JPH::EMotionType::Dynamic;
		break;

	default:
		ME_ASSERT(false, "Assertion Failed: Unhandled BodyType!");
		break;
	}

	JPH::ObjectLayer layer;
	if (motionType == JPH::EMotionType::Static)
		layer = PhysicsLayers::NonMoving;
	else
		layer = PhysicsLayers::Moving;

	JPH::BodyCreationSettings settings(shapeResult.Get(), ConvertToJoltRVec3(transform.Position), ConvertToJoltQuat(transform.Rotation), motionType, layer);

	m_Mass = std::max(desc.Mass, k_MinMass);
	settings.mOverrideMassProperties = JPH::EOverrideMassProperties::CalculateInertia;
	settings.mMassPropertiesOverride.mMass = m_Mass;
	settings.mFriction = std::max(desc.DynamicFriction, 0.0f);
	settings.mRestitution = std::clamp(desc.Restitution, 0.0f, 1.0f);
	settings.mIsSensor = desc.IsTrigger;
	settings.mUserData = static_cast<JPH::uint64>(reinterpret_cast<uintptr_t>(desc.UserData));
	settings.mAllowDynamicOrKinematic = true;

	JPH::BodyInterface& bodyInterface = *Physics3D::GetBodyInterface();
	const JPH::EActivation activation = motionType == JPH::EMotionType::Static ? JPH::EActivation::DontActivate : JPH::EActivation::Activate;
	const JPH::BodyID bodyID = bodyInterface.CreateAndAddBody(settings, activation);
	if (bodyID.IsInvalid())
	{
		ME_CORE_ERROR("BoxCollider: failed to create/add Jolt body");
		return false;
	}

	m_BodyID = bodyID;
	m_Size = size;
	m_LocalSize = desc.Size;
	m_Position = desc.Position;
	m_Rotation = desc.Rotation;
	m_OwnerScale = transform.Scale;
	m_WorldOffset = offset;
	m_Generation = Physics3D::GetGeneration();
	return true;
}

bool Mega::BoxCollider::CreateBoxCollider(const TransformComponent& transform, const Vector3& size, JPH::EMotionType motionType)
{
	BoxColliderDesc desc;
	desc.Size = size;

	switch (motionType) 
	{
	case JPH::EMotionType::Static:
		desc.BodyType = PhysicsBodyType::Static;
		break;

	case JPH::EMotionType::Kinematic:
		desc.BodyType = PhysicsBodyType::Kinematic;
		break;

	case JPH::EMotionType::Dynamic:
		desc.BodyType = PhysicsBodyType::Dynamic;
		break;

	default:
		break;
	}

	return CreateBoxCollider(transform, desc);
}

void Mega::BoxCollider::Destroy()
{
	if (IsValid())
	{
		Physics3D::RemoveActor(m_BodyID);
		JPH::BodyInterface& bodyInterface = *Physics3D::GetBodyInterface();
		if (bodyInterface.IsAdded(m_BodyID))
			bodyInterface.RemoveBody(m_BodyID);
		bodyInterface.DestroyBody(m_BodyID);
	}

	m_BodyID = JPH::BodyID();
	m_Generation = 0;
}

void Mega::BoxCollider::SyncToPhysics(const TransformComponent& transform, float deltaTime)
{
	if (!IsValid()) return;

	JPH::BodyInterface& bodyInterface = *Physics3D::GetBodyInterface();
	const JPH::EMotionType motionType = bodyInterface.GetMotionType(m_BodyID);

	switch (motionType) 
	{
	case JPH::EMotionType::Static:
		bodyInterface.SetPositionAndRotationWhenChanged(m_BodyID, ConvertToJoltRVec3(transform.Position), ConvertToJoltQuat(transform.Rotation),
			JPH::EActivation::DontActivate);
		break;

	case JPH::EMotionType::Kinematic:
		bodyInterface.MoveKinematic(m_BodyID, ConvertToJoltRVec3(transform.Position), ConvertToJoltQuat(transform.Rotation),
			Physics3D::GetFixedTimeStep());
		break;

	case JPH::EMotionType::Dynamic:
		break;
	}
}

void Mega::BoxCollider::SyncFromPhysics(TransformComponent& transform) const
{
	if (!IsValid()) return;

	JPH::BodyInterface& bodyInterface = *Physics3D::GetBodyInterface();
	if (bodyInterface.GetMotionType(m_BodyID) != JPH::EMotionType::Dynamic) return;

	JPH::RVec3 position;
	JPH::Quat rotation;
	bodyInterface.GetPositionAndRotation(m_BodyID, position, rotation);
	transform.Position = ConvertFromJoltRVec3(position);
	transform.Rotation = ConvertJoltQuatToRotation(rotation);
}

void Mega::BoxCollider::Teleport(const TransformComponent& transform)
{
	if (!IsValid()) return;

	JPH::BodyInterface& bodyInterface = *Physics3D::GetBodyInterface();
	const JPH::EMotionType motionType = bodyInterface.GetMotionType(m_BodyID);

	bodyInterface.SetPositionAndRotation(m_BodyID, ConvertToJoltRVec3(transform.Position), ConvertToJoltQuat(transform.Rotation),
		motionType == JPH::EMotionType::Static ? JPH::EActivation::DontActivate : JPH::EActivation::Activate);

	if (motionType == JPH::EMotionType::Dynamic)
	{
		bodyInterface.SetLinearVelocity(m_BodyID, JPH::Vec3::sZero());
		bodyInterface.SetAngularVelocity(m_BodyID, JPH::Vec3::sZero());
	}
}

void Mega::BoxCollider::UpdateLocalBox(const TransformComponent& owner,
	const Vector3& unscaledSize, const Vector3& localPosition, const Vector3& localRotation)
{
	const Vector3 effectiveSize = SanitizeSize(ComponentMultiply(unscaledSize, owner.Scale));
	const Vector3 effectiveOffset = ComponentMultiply(localPosition, owner.Scale);
	const bool needsRebuild = !SameVector(m_Size, effectiveSize) || !SameVector(m_WorldOffset, effectiveOffset) || !SameVector(m_Rotation, localRotation);

	m_LocalSize = unscaledSize;
	m_Position = localPosition;
	m_Rotation = localRotation;
	m_OwnerScale = owner.Scale;
	m_Size = effectiveSize;
	m_WorldOffset = effectiveOffset;

	if (needsRebuild)
		RebuildShape();
}

Mat4x4 Mega::BoxCollider::GetDebugTransform(const TransformComponent& owner) const
{
	const TransformComponent rigidBody{ owner.Position, owner.Rotation,{ 1.0f, 1.0f, 1.0f } };
	const TransformComponent localBox{ m_WorldOffset, m_Rotation, m_Size };
	return rigidBody.GetTransform() * localBox.GetTransform();
}

void Mega::BoxCollider::UpdateBoxSize(const Vector3& newSize)
{
	if (SameVector(m_LocalSize, newSize)) return;
	m_LocalSize = newSize;
	RebuildShape();
}

void Mega::BoxCollider::UpdateBoxPosition(const Vector3& newPosition)
{
	if (SameVector(m_Position, newPosition)) return;
	m_Position = newPosition;
	RebuildShape();
}

void Mega::BoxCollider::UpdateBoxRotation(const Vector3& newRotation)
{
	if (SameVector(m_Rotation, newRotation)) return;
	m_Rotation = newRotation;
	RebuildShape();
}

void Mega::BoxCollider::SetMass(float mass)
{
	m_Mass = std::max(mass, k_MinMass);
	RefreshMassAndInertia();
}

void Mega::BoxCollider::SetMotionType(JPH::EMotionType motionType) const
{
	if (!IsValid()) return;

	auto* bodyInterface = Physics3D::GetBodyInterface();

	if (!bodyInterface) return;

	if (bodyInterface->GetMotionType(m_BodyID) == motionType) return;

	const bool isStatic = motionType == JPH::EMotionType::Static;

	bodyInterface->SetMotionType(m_BodyID, motionType, isStatic ? JPH::EActivation::DontActivate : JPH::EActivation::Activate);
	bodyInterface->SetObjectLayer(m_BodyID, isStatic ? PhysicsLayers::NonMoving : PhysicsLayers::Moving);
}

void Mega::BoxCollider::SetKinematic(bool kinematic)
{
	if (!IsValid()) return;

	JPH::BodyInterface& bodyInterface = *Physics3D::GetBodyInterface();
	if (bodyInterface.GetMotionType(m_BodyID) == JPH::EMotionType::Static)
	{
		ME_CORE_WARN("BoxCollider::SetKinematic: static bodies cannot switch to kinematic");
		return;
	}

	JPH::EMotionType motionType;
	if (kinematic)
		motionType = JPH::EMotionType::Kinematic;
	else
		motionType = JPH::EMotionType::Dynamic;

	bodyInterface.SetMotionType(m_BodyID, motionType, JPH::EActivation::Activate);
}

void Mega::BoxCollider::SetTrigger(bool isTrigger)
{
	if (!IsValid()) return;

	JPH::BodyInterface& bodyInterface = *Physics3D::GetBodyInterface();
	bodyInterface.SetIsSensor(m_BodyID, isTrigger);
	bodyInterface.InvalidateContactCache(m_BodyID);
}

void Mega::BoxCollider::SetMaterial(float staticFriction, float dynamicFriction, float restitution)
{
	(void)staticFriction;
	if (!IsValid()) return;

	JPH::BodyInterface& bodyInterface = *Physics3D::GetBodyInterface();
	bodyInterface.SetFriction(m_BodyID, std::max(dynamicFriction, 0.0f));
	bodyInterface.SetRestitution(m_BodyID, std::clamp(restitution, 0.0f, 1.0f));
}

void Mega::BoxCollider::SetEnableComponentEdit(bool enable)
{
	if (!IsValid()) return;
	m_EnableComponentEdit = enable;
}

bool Mega::BoxCollider::IsValid() const
{
	return !m_BodyID.IsInvalid() && Physics3D::IsInitialized() && Physics3D::GetGeneration();
}

JPH::BodyID Mega::BoxCollider::GetBody() const
{
	return IsValid() ? m_BodyID : JPH::BodyID();
}

bool Mega::BoxCollider::IsStatic() const
{
	return IsValid() && Physics3D::GetBodyInterface()->GetMotionType(m_BodyID) == JPH::EMotionType::Static;
}

bool Mega::BoxCollider::IsKinematic() const
{
	return IsValid() && Physics3D::GetBodyInterface()->GetMotionType(m_BodyID) == JPH::EMotionType::Kinematic;
}

bool Mega::BoxCollider::IsDynamic() const
{
	return IsValid() && Physics3D::GetBodyInterface()->GetMotionType(m_BodyID) == JPH::EMotionType::Dynamic;
}

bool Mega::BoxCollider::IsTrigger() const
{
	return IsValid() && Physics3D::GetBodyInterface()->IsSensor(m_BodyID);
}

void Mega::BoxCollider::RefreshMassAndInertia()
{
	if (!IsValid()) return;

	JPH::PhysicsSystem* physics = Physics3D::GetPhysics();
	JPH::BodyLockWrite lock(physics->GetBodyLockInterface(), m_BodyID);
	if (!lock.Succeeded()) return;

	JPH::Body& body = lock.GetBody();
	if (body.GetMotionType() == JPH::EMotionType::Static) return;

	JPH::MotionProperties* motion = body.GetMotionProperties();
	JPH::MassProperties properties = body.GetShape()->GetMassProperties();
	properties.ScaleToMass(m_Mass);
	motion->SetMassProperties(motion->GetAllowedDOFs(), properties);
}

void Mega::BoxCollider::RebuildShape()
{
	m_Size = SanitizeSize(ComponentMultiply(m_LocalSize, m_OwnerScale));
	m_WorldOffset = ComponentMultiply(m_Position, m_OwnerScale);
	if (!IsValid())
		return;

	JPH::BoxShapeSettings boxSettings(HalfExtent(m_Size), 0.0f);
	const auto boxResult = boxSettings.Create();
	if (boxResult.HasError())
	{
		ME_CORE_ERROR("BoxCollider: rebuilding Jolt inner box failed: {}", boxResult.GetError());
		return;
	}

	JPH::RotatedTranslatedShapeSettings shapeSettings(ToJoltVec3(m_WorldOffset), ConvertToJoltQuat(m_Rotation), boxResult.Get().GetPtr());
	const auto result = shapeSettings.Create();
	if (result.HasError())
	{
		ME_CORE_ERROR("BoxCollider: rebuilding Jolt box failed: {}", result.GetError());
		return;
	}

	JPH::BodyInterface& bodyInterface = *Physics3D::GetBodyInterface();
	const JPH::EMotionType motionType = bodyInterface.GetMotionType(m_BodyID);
	const JPH::EActivation activation = motionType == JPH::EMotionType::Static ? JPH::EActivation::DontActivate : JPH::EActivation::Activate;
	bodyInterface.SetShape(m_BodyID, result.Get(), false, activation);
	RefreshMassAndInertia();
}
