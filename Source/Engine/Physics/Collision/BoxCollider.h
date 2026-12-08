#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"
#include "Components/CoreComponents.h"

#include <Jolt/Jolt.h>
#include <Jolt/Physics/Body/BodyID.h>
#include <Jolt/Physics/Body/MotionProperties.h>

namespace Mega {

	enum class PhysicsBodyType : uint8
	{
		Static,
		Kinematic,
		Dynamic
	};

	struct BoxColliderDesc
	{
		Vector3 Size{ 1.0f, 1.0f, 1.0f };
		PhysicsBodyType BodyType = PhysicsBodyType::Static;
		float Mass = 10.0f;
		float StaticFriction = 0.5f;
		float DynamicFriction = 0.5f;
		float Restitution = 0.6f;
		bool IsTrigger = false;
		void* UserData = nullptr;
		Vector3 Position{ 0.0f, 0.0f, 0.0f };
		Vector3 Rotation{ 0.0f, 0.0f, 0.0f };
	};

	class MEGA_API BoxCollider : public RefCounted
	{
	public:
		BoxCollider() = default;
		~BoxCollider();

		BoxCollider(const BoxCollider&) = delete;
		BoxCollider& operator=(const BoxCollider&) = delete;
		BoxCollider(BoxCollider&&) = delete;
		BoxCollider& operator=(BoxCollider&&) = delete;

		bool CreateBoxCollider(const TransformComponent& transform, const BoxColliderDesc& desc);
		bool CreateBoxCollider(const TransformComponent& transform, const Vector3& size, JPH::EMotionType motionType);
		void Destroy();

		void SyncToPhysics(const TransformComponent& transform, float deltaTime);
		void SyncFromPhysics(TransformComponent& transform) const;
		void Teleport(const TransformComponent& transform);

		void UpdateLocalBox(const TransformComponent& owner, const Vector3& unscaledSize, const Vector3& localPosition, const Vector3& localRotation);
		Mat4x4 GetDebugTransform(const TransformComponent& owner) const;

		void UpdateBoxSize(const Vector3& newSize);
		void UpdateBoxPosition(const Vector3& newPosition);
		void UpdateBoxRotation(const Vector3& newRotation);
		void SetMass(float mass);
		void SetMotionType(JPH::EMotionType motionType) const;
		void SetKinematic(bool kinematic);
		void SetTrigger(bool isTrigger);
		void SetMaterial(float staticFriction, float dynamicFriction, float restitution);
		void SetEnableComponentEdit(bool enable);

		bool IsValid() const;
		JPH::BodyID GetBody() const;
		const Vector3& GetSize() const { return m_Size; }
		bool IsStatic() const;
		bool IsKinematic() const;
		bool IsDynamic() const;
		bool IsTrigger() const;

		inline const bool GetEnableComponentEdit() const { return m_EnableComponentEdit; }

	private:
		void RefreshMassAndInertia();
		void RebuildShape();

	private:
		JPH::BodyID m_BodyID;
		Vector3 m_Size{ 1.0f, 1.0f, 1.0f };
		Vector3 m_LocalSize{ 1.0f, 1.0f, 1.0f };
		Vector3 m_Position{ 0.0f, 0.0f, 0.0f };
		Vector3 m_Rotation{ 0.0f, 0.0f, 0.0f };
		Vector3 m_OwnerScale{ 1.0f, 1.0f, 1.0f };
		Vector3 m_WorldOffset{ 0.0f, 0.0f, 0.0f };
		JPH::EMotionType m_MotionType = JPH::EMotionType::Static;
		float m_Mass = 10.0f;
		uint m_Generation = 0;
		bool m_EnableComponentEdit = false;
	};
}