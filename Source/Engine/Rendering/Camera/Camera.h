#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"

namespace Mega {

	class MEGA_API Camera : public RefCounted
	{
	public:
		Camera();
		virtual ~Camera() = default;

		static Scope<Camera> CreatePerspective(float fov, float aspectRatio, float nearPlane, float farPlane);

		const Vector3& GetPosition() const { return m_Position; }
		const Vector3& GetFront() const { return m_Front; }
		const Vector3& GetRight() const { return m_Right; }
		const Vector3& GetUp() const { return m_Up; }
		//m_Position = position; RecalculateViewMatrix();
		const Mat4x4& GetViewMatrix() const { return m_ViewMatrix; }
		virtual Mat4x4 GetPerspective() const { return Mat4x4(1.0f); }
		virtual Mat4x4 GetPerspectiveInfinite() const { return Mat4x4(1.0f); }
		virtual const float GetNearPlane() const = 0;
		virtual const float GetFarPlane() const = 0;
		virtual const float GetFOV() const = 0;
		virtual const float GetAspectRatio() const = 0;
		void SetPosition(const Vector3& position);
		void SetRotation(float yaw, float pitch);

		void Translate(const Vector3& offset);
		void Rotate(float yawOffset, float pitchOffset);
		void MoveForward(float distance);
		void MoveRight(float distance);
		void MoveUp(float distance);

	protected:
		void CalculateCameraVectors();
		void RecalculateViewMatrix();

	protected:
		float m_Yaw = -90.0f;
		float m_Pitch = 0.0f;

		Vector3 m_Position = { 0.0f, 0.0f, 0.0f };
		Vector3 m_Front = { 0.0f, 0.0f, -1.0 };
		Vector3 m_Up = { 0.0f, 1.0f, 0.0f };
		Vector3 m_Right = { 1.0f, 0.0f, 0.0f };
		Vector3 m_WorldUp = { 0.0f, 1.0f, 0.0f };

		Mat4x4 m_ViewMatrix = Mat4x4(1.0f);
	};
}