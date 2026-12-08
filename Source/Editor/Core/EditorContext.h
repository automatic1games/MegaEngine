#pragma once

#include "Scene/Entity.h"
#include "Scene/Scene.h"

#include <functional>
#include <filesystem>

namespace MegaEditor {

	namespace fs = std::filesystem;

	class EditorContext
	{
	public:
		EditorContext();
		
		Mega::Entity GetSelectedEntity() const { return m_SelectedEntity; }
		void SetSelectedEntity(Mega::Entity entity);
		void SetCurrentScene(Ref<Mega::Scene>& scene);
		void SetSelectedDirectory(const fs::path& directory);
		void DeselectEntity();
		void DeselectDirectory(const fs::path& directory);
		void AddEntitySelectionListener(std::function<void(Mega::Entity)> listener);
		void AddSceneChangeListener(std::function<void(const Ref<Mega::Scene>&)> listener);
		void AddDirectorySelectionListener(std::function<void(const fs::path& directory)> listener);

		const Ref<Mega::Scene>& GetCurrentScene() const { return m_CurrentScene; }
		const fs::path& GetSelectedDirectory() const { return m_SelectedDirectory; }

	private:
		Mega::Entity m_SelectedEntity;
		Ref<Mega::Scene> m_CurrentScene;
		fs::path m_SelectedDirectory;

		std::vector<std::function<void(Mega::Entity)>> m_EntitySelectionListeners;
		std::vector<std::function<void(const Ref<Mega::Scene>&)>> m_SceneChangeListeners;
		std::vector<std::function<void(const fs::path&)>> m_DirectorySelectionListeners;
	};
}