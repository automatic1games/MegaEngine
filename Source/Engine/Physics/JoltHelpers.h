#pragma once

#include "Components/CoreComponents.h"

#include <Jolt/Jolt.h>
#include <Jolt/Math/Vec3.h>
#include <Jolt/Math/Real.h>
#include <Jolt/Math/Quat.h>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace Mega {

	inline JPH::Vec3 ConvertToJoltVec3(const Vector3& v)
	{
		return JPH::Vec3(v.x, v.y, v.z);
	}
	
	inline JPH::RVec3 ConvertToJoltRVec3(const Vector3& v)
	{
		return JPH::RVec3(v.x, v.y, v.z);
	}

	inline Vector3 ConvertFromJoltVec3(JPH::Vec3Arg v)
	{
		return Vector3(v.GetX(), v.GetY(), v.GetZ());
	}

	inline Vector3 ConvertFromJoltRVec3(JPH::RVec3Arg v)
	{
		return Vector3(static_cast<float>(v.GetX()), static_cast<float>(v.GetY()), static_cast<float>(v.GetZ()));
	}

	inline JPH::Quat ConvertToJoltQuat(const Vector3& eulerDegrees)
	{
		const glm::quat q = glm::normalize(glm::quat(glm::radians(eulerDegrees)));
		return JPH::Quat(q.x, q.y, q.z, q.w);
	}

	inline Vector3 ConvertJoltQuatToRotation(JPH::QuatArg rotation)
	{
		const glm::quat q = glm::normalize(glm::quat(rotation.GetW(), rotation.GetX(), rotation.GetY(), rotation.GetZ()));
		return glm::degrees(glm::eulerAngles(q));
	}
}