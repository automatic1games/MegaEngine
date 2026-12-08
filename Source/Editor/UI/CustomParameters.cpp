#define IMGUI_DEFINE_MATH_OPERATORS
#include "UI/CustomParameters.h"
#include "Utils/String.h"
#include "Core/EditorUtils.h"

#include "imgui_internal.h"

void EditorUI::CustomParameters::Checkbox(bool* otherBool, const char* label, bool enabled)
{
	ImGui::BeginDisabled(!enabled);
	ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(0.0f, 0.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0.0f);

	if (ImGui::BeginTable("Parameters Row", 2))
	{
		ImGui::TableNextColumn();
		ImGui::Text(label);
		ImGui::SameLine();

		ImGui::TableNextColumn();
		DrawCheckbox("##", label, Vector4(0.611f, 0.0f, 0.0f, 1.0f), otherBool);
		ImGui::EndTable();
	}

	ImGui::PopStyleVar(2);
	ImGui::EndDisabled();
}

bool EditorUI::CustomParameters::Int1(int* otherInt, const char* label, bool enabled)
{
	bool changed = false;
	ImGui::BeginDisabled(!enabled);
	ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(0.0f, 0.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0.0f);

	if (ImGui::BeginTable("Parameters Row", 2))
	{
		ImGui::TableNextColumn();
		ImGui::Text(label);
		ImGui::SameLine();

		ImGui::TableNextColumn();
		changed = DrawIntParameter("##", label, Vector4(0.611f, 0.0f, 0.0f, 1.0f), otherInt, false);
		ImGui::EndTable();
	}

	ImGui::PopStyleVar(2);
	ImGui::EndDisabled();
	return changed;
}

bool EditorUI::CustomParameters::Float1(float* otherFloat, const char* label, bool enabled)
{
	bool changed = false;
	ImGui::BeginDisabled(!enabled);
	ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(0.0f, 0.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0.0f);

	if (ImGui::BeginTable("Parameters Row", 2))
	{
		ImGui::TableNextColumn();
		ImGui::Text(label);
		ImGui::SameLine();

		ImGui::TableNextColumn();
		changed = DrawFloatParameter("##", label, Vector4(0.611f, 0.0f, 0.0f, 1.0f), otherFloat, false);
		ImGui::EndTable();
	}

	ImGui::PopStyleVar(2);
	ImGui::EndDisabled();
	return changed;
}

bool EditorUI::CustomParameters::Float2(Vector2* otherVector, const char* label, bool enabled)
{
	static const char* componentLabels[2] = { "X", "Y" };
	return DrawFloatComponents(&otherVector->x, 2, componentLabels, label, enabled);
}

bool EditorUI::CustomParameters::Float3(Vector3* otherVector, const char* label, bool enabled)
{
	static const char* componentLabels[3] = { "X", "Y", "Z" };
	return DrawFloatComponents(&otherVector->x, 3, componentLabels, label, enabled);
}

bool EditorUI::CustomParameters::Float4(Vector4* otherVector, const char* label, bool enabled)
{
	static const char* componentLabels[4] = { "R", "G", "B", "A" };
	return DrawFloatComponents(&otherVector->r, 4, componentLabels, label, enabled);
}

bool EditorUI::CustomParameters::DrawFloatParameter(const char* text, const char* groupLabel, Vector4 color, float* parameter, bool labelBox, bool enabled)
{
	ImGui::BeginDisabled(!enabled);
	if (labelBox)
	{
		ImVec2 pos = ImGui::GetCursorScreenPos();
		ImVec2 size = ImGui::CalcTextSize(text);

		float frameHeight = ImGui::GetFrameHeight();
		float paddingX = ImGui::GetStyle().ItemInnerSpacing.x;
		ImVec2 minPos = ImVec2(pos.x - paddingX, pos.y);
		ImVec2 maxPos = ImVec2(pos.x + size.x + paddingX, pos.y + frameHeight);

		ImDrawList* drawList = ImGui::GetWindowDrawList();
		drawList->AddRectFilled(minPos, maxPos, ImGui::GetColorU32(ImVec4(color.r, color.g, color.b, color.a)));
		ImGui::PushFont(MegaEditor::EditorUtils::GetTransformAxesFont());
		ImGui::Text("%s", text);
		ImGui::PopFont();

		ImGui::SameLine(0.0f, paddingX);
	}

	char id[64];
	snprintf(id, sizeof(id), "##%s_%s", groupLabel, text);
	ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.86f, 0.86f, 0.86f, 1.0f));
	bool changed = ImGui::DragFloat(id, parameter, 0.05f, -99999999.0f, 99999999.0f);
	ImGui::PopStyleColor();

	ImGui::EndDisabled();
	return changed;
}

bool EditorUI::CustomParameters::DrawIntParameter(const char* text, const char* groupLabel, Vector4 color, int* parameter, bool labelBox, bool enabled)
{
	ImGui::BeginDisabled(!enabled);
	if (labelBox)
	{
		ImVec2 pos = ImGui::GetCursorScreenPos();
		ImVec2 size = ImGui::CalcTextSize(text);

		float frameHeight = ImGui::GetFrameHeight();
		float paddingX = ImGui::GetStyle().ItemInnerSpacing.x;
		ImVec2 minPos = ImVec2(pos.x - paddingX, pos.y);
		ImVec2 maxPos = ImVec2(pos.x + size.x + paddingX, pos.y + frameHeight);

		ImDrawList* drawList = ImGui::GetWindowDrawList();
		drawList->AddRectFilled(minPos, maxPos, ImGui::GetColorU32(ImVec4(color.r, color.g, color.b, color.a)));
		ImGui::PushFont(MegaEditor::EditorUtils::GetTransformAxesFont());
		ImGui::Text("%s", text);
		ImGui::PopFont();

		ImGui::SameLine(0.0f, paddingX);
	}

	char id[64];
	snprintf(id, sizeof(id), "##%s_%s", groupLabel, text);
	ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.86f, 0.86f, 0.86f, 1.0f));
	bool changed = ImGui::DragInt(id, parameter, 0.05f, -99999999, 99999999);
	ImGui::PopStyleColor();

	ImGui::EndDisabled();
	return changed;
}

void EditorUI::CustomParameters::DrawCheckbox(const char* text, const char* groupLabel, Vector4 color, bool* parameter, bool enabled)
{
	ImGui::BeginDisabled(!enabled);
	char id[64];
	snprintf(id, sizeof(id), "##%s_%s", groupLabel, text);
	ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.86f, 0.86f, 0.86f, 1.0f));
	ImGui::Checkbox(id, parameter);
	ImGui::PopStyleColor();
	ImGui::EndDisabled();
}

bool EditorUI::CustomParameters::DrawFloatComponents(float* components, int count, const char* const* labels, const char* groupLabel, bool enabled)
{
	bool changed = false;
	ImGui::BeginDisabled(!enabled);

	ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(0.0f, 0.0f));
	if (ImGui::BeginTable("Parameters Row", count + 1))
	{
		ImGui::TableNextColumn();
		ImGui::TextUnformatted(groupLabel);

		for (int i = 0; i < count; i++)
		{
			ImGui::TableNextColumn();
			changed |= DrawFloatParameter(labels[i], groupLabel, s_ComponentColors[i], &components[i], true);
		}

		ImGui::EndTable();
	}
	ImGui::PopStyleVar();
	ImGui::EndDisabled();
	return changed;
}
