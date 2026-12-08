#include "ConsolePanel.h"
#include "Utils/DebugTools.h"

#include "imgui.h"

MegaEditor::ConsolePanel::ConsolePanel()
{

}

MegaEditor::ConsolePanel::~ConsolePanel()
{

}

void MegaEditor::ConsolePanel::RenderPanel()
{
	ImGui::Begin("Console"); // Console Panel Begin

	if (ImGui::Button("Clear Console"))
	{
		if (!Mega::Console::GetMessages().empty())
		{
			Mega::Console::ClearConsole();
		}
	}

	ImGui::Separator();

	if (!Mega::Console::GetMessages().empty() && Mega::Console::GetMessages().size() > 0)
	{
		for (String msg : Mega::Console::GetMessages())
		{
			ImGui::Text(msg.c_str());
		}
	}
	
	ImGui::End(); // Console Panel End
}

