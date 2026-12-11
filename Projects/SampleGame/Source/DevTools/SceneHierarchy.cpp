#include "SceneHierarchy.h"
#include "Scene/Entity.h"
#include "Components/CoreComponents.h"
#include "Components/RenderComponents.h"
#include "Rendering/Renderer3D.h"
#include "HierarchyNode.h"

#include <imgui.h>

Dev::SceneHierarchy::SceneHierarchy(const char* name, GameContext& context) : m_Context(context)
{
	m_Context.AddEntitySelectionListener([this](Mega::Entity newEntity)
		{
			m_SelectedEntity = newEntity;
		});
}

Dev::SceneHierarchy::~SceneHierarchy()
{

}

void Dev::SceneHierarchy::Render(bool* isOpen)
{
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 6.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 2.0f));

	ImGui::Begin("Scene", isOpen);

	ImGuiTreeNodeFlags hierarchyNodeFlags = ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_DefaultOpen;
	if (ImGui::TreeNodeEx(m_Context.GetCurrentScene()->GetSceneName().c_str(), hierarchyNodeFlags))
	{
		auto& registry = m_Context.GetCurrentScene()->GetRegistry();
		for (auto e : registry.view<IdComponent>())
		{
			ImGui::SetCursorPosX(0.0f);
			uint64 id = registry.get<IdComponent>(e).GetId();
			bool isSelected = m_SelectedEntity && (m_SelectedEntity.GetComponent<IdComponent>().GetId() == id);

			if (Dev::HierarchyNode::DrawNode(registry.get<TagComponent>(e).Tag.c_str(), id, isSelected))
			{
				m_Context.SetSelectedEntity(Mega::Entity(e, m_Context.GetCurrentScene().Get()));
				ME_EDITOR_TRACE("Selected Entity ID: {0}", id);
			}
		}
		ImGui::TreePop();
	}

	if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !ImGui::IsAnyItemHovered())
	{
		m_Context.DeselectEntity();
		ME_EDITOR_TRACE("Deselected Entity. No active node.");
	}

	if (ImGui::IsWindowHovered() && !ImGui::IsAnyItemHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Right))
		ImGui::OpenPopup("CreatePopup");

	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(20.0f, 10.0f));
	ImGuiWindowFlags popupFlags = ImGuiWindowFlags_NoMove;
	if (ImGui::BeginPopup("CreatePopup", popupFlags))
	{

		ImGui::EndPopup();
	}
	ImGui::PopStyleVar(2);
	ImGui::End();
	ImGui::PopStyleVar(3);
}


