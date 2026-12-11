#pragma once

#include "Scene/Entity.h"
#include "Scene/Scene.h"

#include <functional>
#include <filesystem>

namespace Dev {

	namespace fs = std::filesystem;

	class GameContext
	{
	public:
		GameContext();

		Mega::Entity GetSelectedEntity() const { return m_SelectedEntity; }
		void SetSelectedEntity(Mega::Entity entity);
		void SetCurrentScene(Ref<Mega::Scene>& scene);
		void DeselectEntity();
		void AddEntitySelectionListener(std::function<void(Mega::Entity)> listener);
		void AddSceneChangeListener(std::function<void(const Ref<Mega::Scene>&)> listener);

		const Ref<Mega::Scene>& GetCurrentScene() const { return m_CurrentScene; }

	private:
		Mega::Entity m_SelectedEntity;
		Ref<Mega::Scene> m_CurrentScene;

		std::vector<std::function<void(Mega::Entity)>> m_EntitySelectionListeners;
		std::vector<std::function<void(const Ref<Mega::Scene>&)>> m_SceneChangeListeners;
	};
}