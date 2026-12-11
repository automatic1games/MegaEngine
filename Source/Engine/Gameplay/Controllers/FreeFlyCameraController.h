#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"
#include "Rendering/Camera/Camera.h"

namespace Mega {

	class MEGA_API FreeFlyCameraController
	{
	public:
		void OnUpdate(Camera& camera, float deltaTime);

		inline void SetEnabled(bool enabled) { m_Enabled = enabled; }
		inline void SetMovementSpeed(float speed) { m_MovementSpeed = speed; }
		inline void SetMouseSensitivity(float sensitivity) { m_MouseSensitivity = sensitivity; }

	private:
		bool m_Enabled = false;
		float m_MovementSpeed = 2.0f;
		float m_MouseSensitivity = 0.1f;
		float m_SprintMultiplier = 2.0f;
	};
}