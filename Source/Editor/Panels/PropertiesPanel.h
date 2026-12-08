#pragma once

#include "Core/CoreMinimal.h"
#include "Core/EditorContext.h"

#include <imgui.h>

namespace MegaEditor {

	class PropertiesPanel
	{
	public:
		PropertiesPanel(const char* name, EditorContext& context);
		~PropertiesPanel();

		void RenderPanel();

		void SetDragStrangth(const float& strength);
		void PushTreeNodeStyle();
		void PopTreeNodeStyle();

	private:
		String m_Name = "Details";
		float m_DragStrength = 0.2f;
		EditorContext& m_Context;
		Mega::Entity m_SelectedEntity;
		bool m_EditMaterialOverride = false;
		bool m_ShowMaterialEditor = false;
		size_t m_SelectedMaterialIndex = 0;
	};
}