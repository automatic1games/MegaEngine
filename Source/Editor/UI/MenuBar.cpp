#include "MenuBar.h"
#include "Input/Input.h"
#include "Scene/Entity.h"
#include "Components/CoreComponents.h"
#include "Components/RenderComponents.h"
#include "Rendering/Geometry/PrimitiveShapes.h"
#include "Rendering/Renderer3D.h"
#include "FileSystem/EditorPaths.h"
#include "Core/EditorUtils.h"
#include "UI/ImGuiExtension.h"
#include "Window/ProjectSettings.h"
#include "Window/EditorSettings.h"

MegaEditor::MenuBar::MenuBar(MegaEditor::EditorContext& context) : m_Context(context), m_Scene(nullptr)
{
    m_Context.AddSceneChangeListener([this](const Ref<Mega::Scene>& newScene)
        {
            m_Scene = newScene;
        });
}

MegaEditor::MenuBar::~MenuBar()
{
}

void MegaEditor::MenuBar::RenderMenuBar()
{
    static bool showProjectSettings = false;
    static bool showEditorSettings = false;

    if (showProjectSettings)
    {
        ProjectSettings::ShowWindow(m_Context, &showProjectSettings);
    }

    if (showEditorSettings)
    {
        EditorSettings::ShowWindow(m_Context, &showEditorSettings);
    }

    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("New"))
            {

            }
            if (ImGui::MenuItem("Open", "Ctrl+O"))
            {
                String utf8Path = EditorUtils::OpenFileDialog(L"Project", L"*.mproject", "Project | *.mproject");
                if(!utf8Path.empty())
                {
					ME_EDITOR_INFO("Successfully opened Mega project!");
                }
            }

            if (ImGui::MenuItem("Save", "Ctrl+Shift+S"))
            {
                ME_EDITOR_INFO("Successfully saved Mega project!");
            }

            if (ImGui::MenuItem("Exit"))
            {
                std::exit(EXIT_SUCCESS);
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Edit"))
        {
            if (ImGui::MenuItem("Undo", "Ctrl+Z"))
            {

            }
            if (ImGui::MenuItem("Redo", "Ctrl+Y", false, false))
            {

            }
            ImGui::Separator();
            if (ImGui::MenuItem("Copy", "Ctrl+C"))
            {

            }
            if (ImGui::MenuItem("Paste", "Ctrl+V"))
            {

            }
            if (ImGui::MenuItem("Cut", "Ctrl+X"))
            {
				
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Project Settings"))
            {
                showProjectSettings = true;
            }

            if (ImGui::MenuItem("Editor Settings"))
            {
                showEditorSettings = true;
            }
            ImGui::EndMenu();
        }

        static bool showSaveSceneWindow = false;
        static bool showNewSceneWindow = false;
		if (ImGui::BeginMenu("Scene"))
		{
            if (ImGui::MenuItem("New"))
            {
                showNewSceneWindow = true;
            }

			if (ImGui::MenuItem("Save", "Ctrl+S"))
			{
                showSaveSceneWindow = true;
			}

			if (ImGui::MenuItem("Load", "Ctrl+Shift+L"))
			{
                String utf8Path = EditorUtils::OpenFileDialog(L"Scene", L"*.ilscene", "Scene | *.ilscene");
                ME_CORE_TRACE("Dialog returned: [{0}] (len={1})", utf8Path, utf8Path.size());
                if (!utf8Path.empty())
                {
                    try
                    {
                        Ref<Mega::Scene> loadedScene = Mega::Scene::LoadScene(utf8Path);
                        m_Context.SetCurrentScene(loadedScene);
                    }
                    catch (const std::exception& e) 
                    {
                        ME_EDITOR_ERROR("Failed to load scene: {}", e.what());
                    }
                    catch (...)
                    {
                        ME_EDITOR_ERROR("Failed to load scene: unknown exception");
                    }
                }
			}

			ImGui::EndMenu();
		}

        if (showNewSceneWindow)
        {
            ImVec2 screenSize = EditorUtils::GetScreenSize();
            ImVec2 windowSize = ImVec2(600.0f, 350.0f);
            ImVec2 windowPos = ImVec2((screenSize.x - windowSize.x) * 0.5f, (screenSize.y - windowSize.y) * 0.5f);
            ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
            ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

            ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse;

            if (ImGui::Begin("New Scene", &showNewSceneWindow, flags))
            {
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
                static float padding = 12.0f;
                static float thumbnailSize = 256.0f;
                float cellSize = thumbnailSize + padding;

                float panelWidth = ImGui::GetContentRegionAvail().x;
                int columnCount = (int)(panelWidth / cellSize);

                if (columnCount < 1)
                    columnCount = 1;

                ImGui::Columns(columnCount, 0, false);

                if (ImGui::ImageButton("EmptySceneButton", (ImTextureID)(uintptr_t)MegaEditor::EditorUtils::GetEmptySceneThumbnail(),
                    { 256.0f, 256.0f }))
                {
                    
                }

                ImGui::TextWrapped("Empty Scene");
                ImGui::NextColumn();
                
                if (ImGui::ImageButton("BasicSceneButton", (ImTextureID)(uintptr_t)MegaEditor::EditorUtils::GetBasicSceneThumbnail(),
                    { 256.0f, 256.0f }))
                {

                }

                ImGui::TextWrapped("Basic");
                ImGui::NextColumn();
                ImGui::PopStyleColor();
                ImGui::End();
            }
            ImGui::Columns(1);
        }

        if (showSaveSceneWindow)
        {
            ImVec2 screenSize = EditorUtils::GetScreenSize();
            ImVec2 windowSize = ImVec2(400.0f, 150.0f);
            ImVec2 windowPos = ImVec2((screenSize.x - windowSize.x) * 0.5f, (screenSize.y - windowSize.y) * 0.5f);
            ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
            ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

            ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse;

            if (ImGui::Begin("Save Scene", &showSaveSceneWindow, flags))
            {
                static char textBuffer[256] = "";
                ImGui::InputText("Scene Name", textBuffer, IM_ARRAYSIZE(textBuffer));
                ImGui::PushStyleColor(ImGuiCol_Button, { 0.12f, 0.85f, 0.12f, 1.0f });
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.27f, 0.92f, 0.27f, 1.0f });
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, { 0.058f, 0.56f, 0.058f, 1.0f });
                if (ImGui::Extension::ButtonCenteredOnLine("Confirm", 0.2f))
                {
                    String sceneName(textBuffer);
                    m_Context.GetCurrentScene()->SetSceneName(sceneName);
                    String destination = "Levels/" + sceneName + ".mscene";
                    m_Context.GetCurrentScene()->SaveScene(MegaEditor::EditorContent::Get(destination).string());
                    showSaveSceneWindow = false;
                }
                ImGui::PopStyleColor(3);
                ImGui::SameLine();
                if (ImGui::Extension::ButtonCenteredOnLine("Cancel", 0.5f))
                    showSaveSceneWindow = false;

                ImGui::End();
            }
        }

		if (ImGui::BeginMenu("Create"))
		{
			if (ImGui::MenuItem("Empty Entity"))
			{
				Mega::Entity emptyEntity = m_Context.GetCurrentScene()->CreateEntity("");
				m_Context.SetSelectedEntity(emptyEntity);
			}

            if (ImGui::BeginMenu("3D Objects"))
            {
				if (ImGui::MenuItem("Plane"))
				{
                    AddStaticMeshEntity("Plane", "Resources/EditorContent/Models/SM_Plane.glb");
				}

				if (ImGui::MenuItem("Cube"))
				{
                    AddStaticMeshEntity("Cube", "Resources/EditorContent/Models/SM_Cube.glb");
				}

				if (ImGui::MenuItem("Sphere"))
				{
                    AddStaticMeshEntity("Sphere", "Resources/EditorContent/Models/SM_Sphere.glb");
				}

				if (ImGui::MenuItem("Cylinder"))
				{
                    AddStaticMeshEntity("Cylinder", "Resources/EditorContent/Models/SM_Cylinder.obj");
				}

				if (ImGui::MenuItem("Cone"))
				{
                    AddStaticMeshEntity("Cone", "Resources/EditorContent/Models/SM_Cone.glb");
				}

				if (ImGui::MenuItem("Monkey"))
				{
                    AddStaticMeshEntity("Monkey", "Resources/EditorContent/Models/SM_Monkey.glb");
				}
                ImGui::EndMenu();
            }

			if (ImGui::MenuItem("Directional Light"))
			{
				Mega::Entity directionalLightEntity = m_Context.GetCurrentScene()->CreateEntity("Directional Light");
				m_Context.SetSelectedEntity(directionalLightEntity);
				directionalLightEntity.AddComponent<DirectionalLightComponent>();
				directionalLightEntity.GetComponent<DirectionalLightComponent>().Direction = { -0.2f, -1.0f, -0.3f };
				directionalLightEntity.GetComponent<DirectionalLightComponent>().Color = { 1.0f, 0.89f, 0.96f };
				Mega::Renderer3D::SetDirectionalLight(directionalLightEntity.GetComponent<DirectionalLightComponent>());
			}

            if (ImGui::MenuItem("Point Light"))
            {
                Mega::Entity pointLightEntity = m_Context.GetCurrentScene()->CreateEntity("Point Light");
                m_Context.SetSelectedEntity(pointLightEntity);
                pointLightEntity.AddComponent<PointLightComponent>();
                Mega::Renderer3D::AddPointLight(pointLightEntity.GetHandle(), pointLightEntity.GetComponent<PointLightComponent>());
            }

            if (ImGui::MenuItem("Spot Light"))
            {
                Mega::Entity spotLightEntity = m_Context.GetCurrentScene()->CreateEntity("Spot Light");
                m_Context.SetSelectedEntity(spotLightEntity);
                spotLightEntity.AddComponent<SpotLightComponent>();
                Mega::Renderer3D::AddSpotLight(spotLightEntity.GetHandle(), spotLightEntity.GetComponent<SpotLightComponent>());
            }

            if (ImGui::MenuItem("Skybox"))
            {
                Mega::Entity entity = m_Context.GetCurrentScene()->CreateEntity("Skybox");
                Ref<Mega::Skybox> skybox = CreateRef<Mega::Skybox>();
                m_Context.SetSelectedEntity(entity);
                entity.AddComponent<SkyboxComponent>(skybox);
            }

			if (ImGui::MenuItem("Post Process Volume"))
			{
                Mega::Entity entity = m_Context.GetCurrentScene()->CreateEntity("Post Process Volume");
                m_Context.SetSelectedEntity(entity);
                entity.AddComponent<PostProcessComponent>();
			}

			ImGui::EndMenu();
		}

        ImGui::EndMainMenuBar();
    }
}

void MegaEditor::MenuBar::AddStaticMeshEntity(const String& name, const String& assetPath)
{
    Mega::Entity entity = m_Context.GetCurrentScene()->CreateEntity(name);
        m_Context.SetSelectedEntity(entity);
    Ref<Mega::StaticMesh> staticMesh = CreateRef<Mega::StaticMesh>(assetPath);
    entity.AddComponent<StaticMeshComponent>(staticMesh);
}
