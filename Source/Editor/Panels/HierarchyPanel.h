#pragma once

#include "Core/CoreMinimal.h"
#include "Scene/Scene.h"
#include "Core/EditorContext.h"

namespace MegaEditor {

	class HierarchyPanel
	{
	public:
		HierarchyPanel(const char* name, EditorContext& context);
		~HierarchyPanel();

		void RenderHierarchyrPanel(const Ref<Mega::Scene>& scene);

	private:
		String m_Name = "Hierachy";
		EditorContext& m_Context;
		Mega::Entity m_SelectedEntity;
	};
}