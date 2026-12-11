#include "Gizmos.h"
#include "Input/Input.h"
#include "Components/CoreComponents.h"

#include <ImGuizmo.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_decompose.hpp>

Dev::Gizmos::Gizmos(GameContext& context) : m_Context(context)
{
	m_Context.AddEntitySelectionListener([this](Mega::Entity newEntity)
		{
			m_SelectedEntity = newEntity;
		});
}

Dev::Gizmos::~Gizmos()
{
}

void Dev::Gizmos::Render(const Mat4x4& viewMatrix, const Mat4x4& projectionMatrix, const Vector2& windowSize)
{
	if (m_SelectedEntity && m_SelectedEntity.HasComponent<TransformComponent>())
	{
		ImGuizmo::SetOrthographic(false);
		ImGuizmo::SetDrawlist(ImGui::GetBackgroundDrawList());
		const ImGuiViewport* viewport = ImGui::GetMainViewport();

		ImGuizmo::SetRect(viewport->Pos.x, viewport->Pos.y, viewport->Size.x, viewport->Size.y);

		Mat4x4 transform = m_SelectedEntity.GetComponent<TransformComponent>().GetTransform();

		if (Mega::Input::IsKeyClicked(Mega::FBK_KEY_W))
			m_GizmoTransformType = GizmoTransformType::Translate;
		if (Mega::Input::IsKeyClicked(Mega::FBK_KEY_E))
			m_GizmoTransformType = GizmoTransformType::Rotate;
		if (Mega::Input::IsKeyClicked(Mega::FBK_KEY_R))
			m_GizmoTransformType = GizmoTransformType::Scale;

		if (Mega::Input::IsKeyClicked(Mega::FBK_KEY_SPACE))
			m_GizmoTransformType = static_cast<GizmoTransformType>((static_cast<int>(m_GizmoTransformType) + 1) % 3);

		ImGuizmo::OPERATION operation = ImGuizmo::OPERATION::TRANSLATE;
		ImGuizmo::MODE mode = ImGuizmo::WORLD;

		switch (m_GizmoTransformType)
		{
		case GizmoTransformType::Translate:
			operation = ImGuizmo::OPERATION::TRANSLATE;
			break;
		case GizmoTransformType::Rotate:
			operation = ImGuizmo::OPERATION::ROTATE;
			break;
		case GizmoTransformType::Scale:
			operation = ImGuizmo::OPERATION::SCALE;
			mode = ImGuizmo::LOCAL;
			break;
		default:
			break;
		}

		float gizmoSnapValues[3] = { m_GridSize * 0.1f, m_GridSize * 0.1f, m_GridSize * 0.1f };

		if (ImGuizmo::Manipulate(glm::value_ptr(viewMatrix), glm::value_ptr(projectionMatrix), operation,
			mode, glm::value_ptr(transform), nullptr, m_Snap ? gizmoSnapValues : nullptr))
		{
			float translation[3], rotation[3], scale[3];
			ImGuizmo::DecomposeMatrixToComponents(glm::value_ptr(transform), translation, rotation, scale);

			m_SelectedEntity.GetComponent<TransformComponent>().Position = Vector3(translation[0], translation[1], translation[2]);
			m_SelectedEntity.GetComponent<TransformComponent>().Rotation = Vector3(rotation[0], rotation[1], rotation[2]);
			m_SelectedEntity.GetComponent<TransformComponent>().Scale = Vector3(scale[0], scale[1], scale[2]);
		}
	}
}
