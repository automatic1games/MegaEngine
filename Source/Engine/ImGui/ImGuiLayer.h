#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"
#include "Layers/Layer.h"

#include "imgui.h"

namespace Mega {

	class MEGA_API ImGuiLayer : public Layer, public RefCounted
	{
	public:
		ImGuiLayer();
		~ImGuiLayer() = default;

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnEvent(Event& event) override;

        ImGuiContext* GetContext() const { return m_Context; }

		void Begin();
		void End();

		void BlockEvents(bool block) { m_BlockEvents = block; }

		uint32_t GetActiveWidgetID() const;
	private:
		bool m_BlockEvents = true;
		ImGuiContext* m_Context = nullptr;
		ImGuiIO* m_IO = nullptr;
	};
}