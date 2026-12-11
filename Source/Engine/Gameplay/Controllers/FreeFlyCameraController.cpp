#include "FreeFlyCameraController.h"
#include "Input/Input.h"

void Mega::FreeFlyCameraController::OnUpdate(Camera& camera, float deltaTime)
{
	if (!m_Enabled) return;

    const Vector2 mouseDelta = Input::GetMouseDelta();
    camera.Rotate(mouseDelta.x * m_MouseSensitivity, -mouseDelta.y * m_MouseSensitivity);

    float speed = m_MovementSpeed;

    if (Input::IsKeyDown(FBK_KEY_LSHIFT))
        speed *= m_SprintMultiplier;

    Vector3 direction(0.0f);

    if (Input::IsKeyDown(FBK_KEY_W))
        direction += camera.GetFront();

    if (Input::IsKeyDown(FBK_KEY_S))
        direction -= camera.GetFront();

    if (Input::IsKeyDown(FBK_KEY_D))
        direction += camera.GetRight();

    if (Input::IsKeyDown(FBK_KEY_A))
        direction -= camera.GetRight();

    if (Input::IsKeyDown(FBK_KEY_E))
        direction.y += 1.0f;

    if (Input::IsKeyDown(FBK_KEY_Q))
        direction.y -= 1.0f;

    if (Mathf::DotProduct(direction, direction) > 0.0f)
    {
        direction = Mathf::Normalize(direction);
        camera.Translate(direction * speed * deltaTime);
    }
}
