#include "StatsPanel.h"
#include "Utils/DebugTools.h"

MegaEditor::StatsPanel::StatsPanel()
{

}

MegaEditor::StatsPanel::StatsPanel(const char* name) : m_Name(name)
{

}

MegaEditor::StatsPanel::~StatsPanel()
{

}

void MegaEditor::StatsPanel::RenderPanel()
{
	ImGui::Begin(m_Name.c_str());
	ImGui::Text("Frames per second: %.1f", ImGui::GetIO().Framerate);
	ImGui::Text("Application average %.3f ms/frame", 1000.0f / ImGui::GetIO().Framerate);
	ImGui::Text("Draw Calls: %d", Mega::Console::GetDrawCalls());
	ImGui::Text("Vertices: %llu", static_cast<unsigned long long>(Mega::Console::GetVertexCount()));
	ImGui::Text("Indices: %llu", static_cast<unsigned long long>(Mega::Console::GetIndexCount()));
	ImGui::End();
}
