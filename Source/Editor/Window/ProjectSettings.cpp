#include "ProjectSettings.h"
#include "Rendering/Renderer3D.h"
#include "FileSystem/EditorPaths.h"
#include "Core/EditorUtils.h"
#include "UI/ImGuiExtension.h"

String MegaEditor::ProjectSettings::s_WindowName = "Project Settings";

MegaEditor::ProjectSettings::ProjectSettings()
{
}

MegaEditor::ProjectSettings::~ProjectSettings()
{
}

void MegaEditor::ProjectSettings::ShowWindow(EditorContext& context, bool* isOpen)
{
    if (ImGui::Begin(s_WindowName.c_str(), isOpen))
    {
        ImGui::Text("In Progress");
    }
    ImGui::End();
}
