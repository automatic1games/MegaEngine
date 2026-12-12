#include "ImGuiLayer.h"
#include "Core/Application.h"
#include "Input/Input.h"

#include <imgui_impl_sdl3.h>
#include <imgui_impl_opengl3.h>
#include <ImGuizmo.h>
#include <stdexcept>

Mega::ImGuiLayer::ImGuiLayer() : Layer("ImGuiLayer"), m_IO(nullptr)
{

}

void Mega::ImGuiLayer::OnAttach()
{
	IMGUI_CHECKVERSION();
	m_Context = ImGui::CreateContext();
	ImGui::SetCurrentContext(m_Context);
	m_IO = &ImGui::GetIO();
    m_IO->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    m_IO->ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    m_IO->ConfigFlags |= ImGuiConfigFlags_DockingEnable;

	ImGui::StyleColorsLight();

	Mega::Window& window = Mega::Application::Get().GetWindow();
	SDL_Window* sdlWindow = window.GetSDLWindow();
	SDL_GLContext glContext = window.GetGLContext();

	ImGuiStyle& style = ImGui::GetStyle();
	style.ScaleAllSizes(window.GetMainScale());
	style.FontScaleDpi = window.GetMainScale();
	m_IO->ConfigDpiScaleFonts = true;
	m_IO->ConfigDpiScaleViewports = false;
	m_IO->ConfigDockingAlwaysTabBar = true;
	style.AntiAliasedFill = true;

	SDL_GL_MakeCurrent(sdlWindow, glContext);

	if (!ImGui_ImplSDL3_InitForOpenGL(sdlWindow, glContext))
	{
		ImGui::DestroyContext(m_Context);
        m_Context = nullptr;
        m_IO = nullptr;
        throw std::runtime_error("ImGui SDL3 initialization failed!");
	}

	if (!ImGui_ImplOpenGL3_Init("#version 450"))
	{
		ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext(m_Context);
        m_Context = nullptr;
        m_IO = nullptr;
        throw std::runtime_error("ImGui OpenGL3 initialization failed!");
	}

    window.SetRawEventCallback([context = m_Context](const void* rawEvent)
    {
        ImGui::SetCurrentContext(context);
        ImGui_ImplSDL3_ProcessEvent(static_cast<const SDL_Event*>(rawEvent));
    });
}

void Mega::ImGuiLayer::OnDetach()
{
	if (!m_Context)
		return;

	auto& window = Mega::Application::Get().GetWindow();

	window.SetRawEventCallback(nullptr);

	ImGui::SetCurrentContext(m_Context);

	SDL_GL_MakeCurrent(window.GetSDLWindow(), window.GetGLContext());

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplSDL3_Shutdown();

	ImGui::DestroyContext(m_Context);

	m_Context = nullptr;
	m_IO = nullptr;
}

void Mega::ImGuiLayer::OnEvent(Mega::Event& event)
{
    // SDL events are forwarded by the raw callback registered in OnAttach.
    (void)event;
}

void Mega::ImGuiLayer::Begin()
{
    ImGui::SetCurrentContext(m_Context);
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplSDL3_NewFrame();
	ImGui::NewFrame();
	ImGuizmo::BeginFrame();
}

void Mega::ImGuiLayer::End()
{
	ImGui::SetCurrentContext(m_Context);

	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

}
