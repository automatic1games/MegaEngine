#pragma once

#include "Core/CoreMinimal.h"
#include "Physics/Collision/BoxCollider.h"
#include "Physics/Collision/SphereCollider.h"
#include "Physics/Collision/CapsuleCollider.h"
#include "Physics/Collision/ConvexCollider.h"
#include "Physics/Simulation/Rigidbody.h"

struct BoxColliderComponent
{
	Ref<Mega::BoxCollider> Collider;
	Vector3 Position = { 0.0f, 0.0f, 0.0f };
	Vector3 Rotation = { 0.0f, 0.0f, 0.0f };
	Vector3 Size = { 1.0f, 1.0f, 1.0f };
	JPH::EMotionType MotionType = JPH::EMotionType::Static;

	BoxColliderComponent() = default;
	BoxColliderComponent(const BoxColliderComponent&) = default;
	BoxColliderComponent(const Ref<Mega::BoxCollider>& collider) : Collider(collider)
	{
	}
};

struct SphereColliderComponent
{
	Ref<Mega::SphereCollider> Collider;

	SphereColliderComponent() = default;
	SphereColliderComponent(const SphereColliderComponent&) = default;
};

struct CapsuleColliderComponent
{
	Ref<Mega::CapsuleCollider> Collider;

	CapsuleColliderComponent() = default;
	CapsuleColliderComponent(const CapsuleColliderComponent&) = default;
};

struct ConvexColliderComponent
{
	Ref<Mega::ConvexCollider> Collider;

	ConvexColliderComponent() = default;
	ConvexColliderComponent(const ConvexColliderComponent&) = default;
};

struct RigidbodyComponent
{
	Ref<Mega::Rigidbody> Body;

	RigidbodyComponent() = default;
	RigidbodyComponent(const RigidbodyComponent&) = default;
};