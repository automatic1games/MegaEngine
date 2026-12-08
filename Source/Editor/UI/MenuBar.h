#pragma once

#include "Scene/Scene.h"
#include "Core/EditorContext.h"

namespace MegaEditor {

	class MenuBar
	{
	public:
		MenuBar(EditorContext& context);
		~MenuBar();

		void RenderMenuBar();

	private:
		void AddStaticMeshEntity(const String& name, const String& path);

	private:
		EditorContext& m_Context;
		Ref<Mega::Scene> m_Scene;
	};
}