#include "EditorViewport.h"
#include "Core/Application.h"
#include "Input/Input.h"
#include "Utils/DebugTools.h"
#include "Rendering/Geometry/PrimitiveShapes.h"
#include "Core/EditorUtils.h"
#include "Rendering/Targets/Framebuffer.h"
#include "Rendering/Renderer3D.h"

#include <imgui_impl_sdl3.h>
#include <imgui_impl_opengl3.h>
#include <ImGuizmo.h>

MegaEditor::EditorViewport::EditorViewport() 
    : Layer("EditorLayer"), io(nullptr), m_HierarchyPanel("Hierarchy", m_EditorContext), m_PropertiesPanel("Details", m_EditorContext),
    m_ViewportPanel("Viewport", m_EditorContext), m_MenuBar(m_EditorContext), m_AssetBrowser("Content Browser", m_EditorContext)
{
    m_EditorIni = Mega::EngineContent::GetRoot("Engine/Source/Editor/MegaEditor.ini").string();
}

MegaEditor::EditorViewport::~EditorViewport()
{
    
}

void MegaEditor::EditorViewport::OnAttach()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    io = &ImGui::GetIO();
    io->IniFilename = m_EditorIni.c_str();
    io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io->ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io->ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io->ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
    io->ConfigFlags |= ImGuiConfigFlags_DpiEnableScaleViewports;
    io->ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

    io->FontDefault = io->Fonts->AddFontFromFileTTF(MegaEditor::EditorContent::Get("Fonts/RobotoMono/RobotoMono-Medium.ttf").string().c_str(), 16.0f);

    ImGui::FireboxClassicDarkStyle();

    Mega::Window& window = Mega::Application::Get().GetWindow();
    SDL_Window* sdlWindow = window.GetSDLWindow();
    SDL_GLContext glContext = window.GetGLContext();

    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(window.GetMainScale());
    style.FontScaleDpi = window.GetMainScale();
    io->ConfigDpiScaleFonts = true;
    io->ConfigDpiScaleViewports = true;
	io->ConfigDockingAlwaysTabBar = true;
    style.AntiAliasedFill = true;

    ImGui_ImplSDL3_InitForOpenGL(sdlWindow, glContext);
    ImGui_ImplOpenGL3_Init();

    MegaEditor::EditorUtils::Init(io);

    m_StatsPanel = MegaEditor::StatsPanel("Stats");

    m_EditorCamera = CreateRef<Mega::PerspectiveCamera>(60.0f, 16.0f / 9.0f,
        0.01f, 1000.0f);
    m_EditorCamera->SetInputEnabled(false);
    m_EditorCamera->SetPosition({ 0.0f, 2.0f, 1.0f });

    m_JerrycanMesh = CreateRef<Mega::StaticMesh>("Resources/EditorContent/Models/SM_Jerrycan.gltf");
    m_JerrycanMaterial = CreateRef<Mega::Material>();
    m_JerrycanMaterial->SetDiffuseTexture(Mega::Texture::Create("Resources/EditorContent/Textures/T_Jerrycan_BC.png"));
    m_JerrycanMaterial->SetNormalTexture(Mega::Texture::Create("Resources/EditorContent/Textures/T_Jerrycan_N.png"));
    m_JerrycanMaterial->SetRoughnessTexture(Mega::Texture::Create("Resources/EditorContent/Textures/T_Jerrycan_R.png"));
    m_JerrycanMaterial->SetMetallicTexture(Mega::Texture::Create("Resources/EditorContent/Textures/T_Jerrycan_M.png"));
    m_JerrycanMesh->SetMaterial(0, m_JerrycanMaterial);
    m_JerrycanEntity = m_EditorContext.GetCurrentScene()->CreateEntity("Jerrycan");
    m_JerrycanEntity.AddComponent<StaticMeshComponent>(m_JerrycanMesh);
    m_JerrycanEntity.GetComponent<TransformComponent>().Position.y = 0.5f;

    m_GunMesh = CreateRef<Mega::StaticMesh>("Resources/EditorContent/Models/GLOCK19.glb");
    m_GunMaterial = CreateRef<Mega::Material>();
    m_GunMaterial->SetDiffuseTexture(Mega::Texture::Create("Resources/EditorContent/Textures/glock_4K_BaseColor.png"));
    m_GunMaterial->SetNormalTexture(Mega::Texture::Create("Resources/EditorContent/Textures/glock_4K_Normal.png"));
    m_GunMaterial->SetRoughnessTexture(Mega::Texture::Create("Resources/EditorContent/Textures/glock_4K_Roughness.png"));
    m_GunMaterial->SetMetallicTexture(Mega::Texture::Create("Resources/EditorContent/Textures/glock_4K_Metallic.png"));
    m_GunMesh->SetMaterial(0, m_GunMaterial);
    m_GunEntity = m_EditorContext.GetCurrentScene()->CreateEntity("Gun");
    m_GunEntity.AddComponent<StaticMeshComponent>(m_GunMesh);

    m_RifleMesh = CreateRef<Mega::StaticMesh>("Resources/EditorContent/Models/SM_AKM.glb");

    m_RifleMaterial = CreateRef<Mega::Material>();
    m_RifleMaterial->SetDiffuseTexture(Mega::Texture::Create("Resources/EditorContent/Textures/akm_Base_Color.tga"));
    m_RifleMaterial->SetNormalTexture(Mega::Texture::Create("Resources/EditorContent/Textures/akm_Normal_OpenGL.tga"));
    m_RifleMaterial->SetRoughnessTexture(Mega::Texture::Create("Resources/EditorContent/Textures/akm_Roughness.tga"));
    m_RifleMaterial->SetMetallicTexture(Mega::Texture::Create("Resources/EditorContent/Textures/akm_Metallic.tga"));
      
    m_RifleMaterialMag = CreateRef<Mega::Material>();
    m_RifleMaterialMag->SetDiffuseTexture(Mega::Texture::Create("Resources/EditorContent/Textures/magazine_Base_Color.tga"));
    m_RifleMaterialMag->SetNormalTexture(Mega::Texture::Create("Resources/EditorContent/Textures/magazine_Normal_OpenGL.tga"));
    m_RifleMaterialMag->SetRoughnessTexture(Mega::Texture::Create("Resources/EditorContent/Textures/magazine_Roughness.tga"));
    m_RifleMaterialMag->SetMetallicTexture(Mega::Texture::Create("Resources/EditorContent/Textures/magazine_Metallic.tga"));

    m_RifleMesh->SetMaterial(0, m_RifleMaterial);
    m_RifleMesh->SetMaterial(1, m_RifleMaterialMag);
    m_RifleEntity = m_EditorContext.GetCurrentScene()->CreateEntity("Rifle");
    m_RifleEntity.AddComponent<StaticMeshComponent>(m_RifleMesh);

    
}

void MegaEditor::EditorViewport::OnDetach()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyPlatformWindows();
    ImGui::DestroyContext();
}

void MegaEditor::EditorViewport::OnUpdate(float deltaTime)
{
    if (m_ViewportPanel.IsFocused() && Mega::Input::IsMouseButtonDown(Mega::FBK_MOUSE_BUTTON_RIGHT))
    {
        m_EditorCamera->SetInputEnabled(true);
        SDL_HideCursor();
    }
    else if (Mega::Input::IsMouseButtonReleased(Mega::FBK_MOUSE_BUTTON_RIGHT))
    {
        m_EditorCamera->SetInputEnabled(false);
        SDL_ShowCursor();
    }
    m_EditorCamera->OnUpdate(deltaTime);
    m_EditorCamera->SetCameraSpeed(m_ViewportPanel.GetCamaraSpeedParam());
    if(m_ViewportPanel.GetViewportSize().x > 0.0f && m_ViewportPanel.GetViewportSize().y > 0.0f)
        m_EditorCamera->SetAspectRatio(m_ViewportPanel.GetViewportSize().x / m_ViewportPanel.GetViewportSize().y);

    if (m_EditorContext.GetSelectedEntity() && Mega::Input::IsKeyClicked(Mega::FBK_KEY_DELETE))
        m_EditorContext.GetCurrentScene()->DestroyEntity(m_EditorContext.GetSelectedEntity());

    if (Mega::Input::IsKeyClicked(Mega::FBK_KEY_P))
        ME_CONSOLE_PRINT("Number of point lights: " + std::to_string(Mega::Renderer3D::GetPointLights().size()));

    m_EditorContext.GetCurrentScene()->OnUpdate(deltaTime);
}

void MegaEditor::EditorViewport::OnPhysicsUpdate(float deltaTime)
{
    m_EditorContext.GetCurrentScene()->OnPhysicsUpdate(deltaTime);
}

void MegaEditor::EditorViewport::OnRender(float deltaTime)
{
    Mega::Renderer3D::BeginScene(*m_EditorCamera);
    m_EditorContext.GetCurrentScene()->OnRender(deltaTime);
    Mega::Renderer3D::EndScene();
    Mega::Renderer3D::SetGridSize(m_ViewportPanel.GetGridSize());
    Mega::Renderer3D::SetActiveViewMode(static_cast<Mega::ViewMode>(m_ViewportPanel.GetViewMode()));
}

void MegaEditor::EditorViewport::OnEvent(Mega::Event& event)
{
    Mega::Window& window = Mega::Application::Get().GetWindow();
    window.SetRawEventCallback([](const void* rawEvent)
        {
            ImGui_ImplSDL3_ProcessEvent(static_cast<const SDL_Event*>(rawEvent));
        });
}

void MegaEditor::EditorViewport::OnEditorUIRender()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ImGuizmo::BeginFrame();

    m_MenuBar.RenderMenuBar();
    float menuBarHeight = ImGui::GetFrameHeight();


    m_DockNodeFlags = ImGuiDockNodeFlags_None;
    m_WindowFlags = ImGuiWindowFlags_NoDocking;

    ImGuiViewport* viewport = ImGui::GetMainViewport();

    ImVec2 rootPos = viewport->Pos;
    rootPos.y += menuBarHeight;
    ImGui::SetNextWindowPos(rootPos);
    ImVec2 rootSize = viewport->Size;
    rootSize.y -= menuBarHeight;
    ImGui::SetNextWindowSize(rootSize);
    ImGui::SetNextWindowViewport(viewport->ID);

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    m_WindowFlags |= ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove;
    m_WindowFlags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(1.0f, 0.0f));
    ImGui::Begin("Root", nullptr, m_WindowFlags);
    ImGui::PopStyleVar();
    ImGui::PopStyleVar(2);

    if (io->ConfigFlags & ImGuiConfigFlags_DockingEnable)
    {
        ImGuiID dockspaceID = ImGui::GetID("Root");
        ImGui::DockSpace(dockspaceID, ImVec2(0.0f, 0.0f), m_DockNodeFlags);
        
    }
    ImGui::End();

    
    m_ViewportPanel.RenderViewport(m_EditorCamera->GetViewMatrix(), m_EditorCamera->GetPerspective());

    m_ViewportPanel.SetMenuBarHeight(menuBarHeight);
    m_AssetBrowser.RenderPanel();
    m_HierarchyPanel.RenderHierarchyrPanel(m_EditorContext.GetCurrentScene());

    m_PropertiesPanel.RenderPanel();
    m_ConsolePanel.RenderPanel();
    m_StatsPanel.RenderPanel();
    
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    if (io->ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        Mega::Window& backupMainWindow = Mega::Application::Get().GetWindow();
        SDL_Window* backupSDLWindow = backupMainWindow.GetSDLWindow();
        SDL_GLContext backupCurrentContext = backupMainWindow.GetGLContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        SDL_GL_MakeCurrent(backupSDLWindow, backupCurrentContext);
    }
}
