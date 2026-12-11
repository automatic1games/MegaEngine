#pragma once

#include "Core/CoreMinimal.h"
#include "Scene/Scene.h"
#include "GameContext.h"

namespace Dev {

	class SceneHierarchy
	{
	public:
		SceneHierarchy(const char* name, GameContext& context);
		~SceneHierarchy();

		void Render(bool* isOpen);

	private:
		Mega::Entity m_SelectedEntity;
		GameContext& m_Context;
	};
}