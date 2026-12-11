#include "Application.h"
#include "Input/Input.h"
#include "Utils/DebugTools.h"
#include "Utils/Timer.h"
#include "Utils/String.h"
#include "Rendering/Renderer3D.h"
#include "Physics/Physics3D.h"

Mega::Application* Mega::Application::s_Instance = nullptr;

Mega::Application::Application()
{
    s_Instance = this;
    m_Window = std::make_unique<Window>(WindowProperties("Game", 1600, 900));
    m_Window->Create();
    m_ImGuiLayer = CreateRef<ImGuiLayer>();
}

Mega::Application::~Application()
{
    
}

void Mega::Application::PushLayer(Layer* layer)
{
    m_LayerStack.PushLayer(layer);
}

void Mega::Application::PushOverlay(Layer* layer)
{
    m_LayerStack.PushOverlay(layer);
}

ImGuiContext* Mega::Application::GetImGuiContext(ImGuiMemAllocFunc& alloc,
    ImGuiMemFreeFunc& free, void*& userData) const
{
    ImGui::GetAllocatorFunctions(&alloc, &free, &userData);
    return m_ImGuiLayer->GetContext();
}

void Mega::Application::Run()
{
    m_Window->SetMaxFPS(165.0f);

    Renderer3D::Init();
    ME_ASSERT(Physics3D::Init(), "Assertion Failed: Physics3D failed to initialize!");

    m_ImGuiLayer->OnAttach();

    for (Layer* layer : m_LayerStack)
    {
        ME_CORE_TRACE("DefaultShader in OnAttach: {0}", (uint64_t)Mega::Renderer3D::GetLitShader().Get());
        layer->OnAttach();
    }
	Timer timer;

    m_Window->SetEventCallback([this](Event& e)
        {
            for (auto it = m_LayerStack.begin(); it != m_LayerStack.end(); it++)
            {
                if (e.Handled) break;
                (*it)->OnEvent(e);
            }
        });

    while (m_Window->IsRunning())
    {
        Console::SetDrawCalls(0);
        m_Window->PerformanceCounterStart();
        m_Window->PollEvents();

		timer.Tick();

        m_ImGuiLayer->Begin();

        for (Layer* layer : m_LayerStack)
        {
            layer->OnUpdate(timer.GetDeltaTime());
        }

        for (Layer* layer : m_LayerStack)
        {
            layer->OnPhysicsUpdate(timer.GetDeltaTime());
        }

        for (Layer* layer : m_LayerStack)
        {
            layer->OnRender(timer.GetDeltaTime());
        }

        for (Layer* layer : m_LayerStack)
        {
            layer->OnImGuiRender();
        }

        m_ImGuiLayer->End();

        Input::OnInputUpdate();

        m_Window->SwapBuffers();

        m_Window->PerformanceCounterEnd();
    }
    for (Layer* layer : m_LayerStack)
    {
        layer->OnDetach();
    }

    m_ImGuiLayer->OnDetach();

    Physics3D::Cleanup();
    Renderer3D::Shutdown();
}
