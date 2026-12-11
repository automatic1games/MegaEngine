#include "Camera.h"
#include "PerspectiveCamera.h"
#include "Input/Input.h"
#include "Core/Log.h"
#include "Utils/String.h"

Mega::Camera::Camera()
{
	CalculateCameraVectors();
	RecalculateViewMatrix();
}

void Mega::Camera::CalculateCameraVectors()
{
	Vector3 direction;
	direction.x = cos(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
	direction.y = sin(glm::radians(m_Pitch));
	direction.z = sin(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
	m_Front = glm::normalize(direction);
	m_Right = glm::normalize(glm::cross(m_Front, m_WorldUp));
	m_Up = glm::normalize(glm::cross(m_Right, m_Front));
}

void Mega::Camera::RecalculateViewMatrix()
{
	m_ViewMatrix = glm::lookAt(m_Position, m_Position + m_Front, m_Up);
}

Scope<Mega::Camera> Mega::Camera::CreatePerspective(float fov, float aspectRatio, float nearPlane, float farPlane)
{
	return CreateScope<PerspectiveCamera>(fov, aspectRatio, nearPlane, farPlane);
}

const float Mega::Camera::GetNearPlane() const
{
	return 0.0f;
}

const float Mega::Camera::GetFarPlane() const
{
	return 0.0f;
}

const float Mega::Camera::GetFOV() const
{
	return 0.0f;
}

const float Mega::Camera::GetAspectRatio() const
{
	return 0.0f;
}

void Mega::Camera::SetPosition(const Vector3& position)
{
	m_Position = position;
	RecalculateViewMatrix();
}

void Mega::Camera::SetRotation(float yaw, float pitch)
{
	m_Yaw = yaw;
	m_Pitch = glm::clamp(pitch, -89.0f, 89.0f);

	CalculateCameraVectors();
	RecalculateViewMatrix();
}

void Mega::Camera::Translate(const Vector3& offset)
{
	SetPosition(m_Position + offset);
}

void Mega::Camera::Rotate(float yawOffset, float pitchOffset)
{
	SetRotation(m_Yaw + yawOffset, m_Pitch + pitchOffset);
}

void Mega::Camera::MoveForward(float distance)
{
	Translate(m_Front * distance);
}

void Mega::Camera::MoveRight(float distance)
{
	Translate(m_Right * distance);
}

void Mega::Camera::MoveUp(float distance)
{
	Translate(m_Up * distance);
}
