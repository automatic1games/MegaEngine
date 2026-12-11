#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"
#include "Layers/LayerStack.h"
#include "Core/Window.h"
#include "ImGui/ImGuiLayer.h"

#include <memory>

namespace Mega {

	class MEGA_API Application
	{
	public:
		Application();
		~Application();

		void Run();

		void PushLayer(Layer* layer);
		void PushOverlay(Layer* layer);

		ImGuiContext* GetImGuiContext(ImGuiMemAllocFunc& alloc, ImGuiMemFreeFunc& free, void*& userData) const;

		static Application& Get()
		{
			return *s_Instance;
		}

		Window& GetWindow() 
		{ 
			return *m_Window; 
		}

        // Call once from each game module, after the engine initializes ImGui.
        void BindImGuiContext()
        {
            ImGuiMemAllocFunc alloc = nullptr;
            ImGuiMemFreeFunc free = nullptr;
            void* userData = nullptr;
            ImGuiContext* context = GetImGuiContext(alloc, free, userData);
            ImGui::SetAllocatorFunctions(alloc, free, userData);
            ImGui::SetCurrentContext(context);
        }

    private:
		static Application* s_Instance;
		LayerStack m_LayerStack;
		std::unique_ptr<Window> m_Window;
		std::string m_WindowName;
		Ref<ImGuiLayer> m_ImGuiLayer = nullptr;
	};

	Application* CreateApp();
}