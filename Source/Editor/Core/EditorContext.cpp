#include "EditorContext.h"

MegaEditor::EditorContext::EditorContext() : m_CurrentScene(CreateRef<Mega::Scene>())
{
}

void MegaEditor::EditorContext::SetSelectedEntity(Mega::Entity entity)
{
	m_SelectedEntity = entity;
	for (auto& listener : m_EntitySelectionListeners)
		listener(m_SelectedEntity);
}

void MegaEditor::EditorContext::DeselectEntity()
{
	SetSelectedEntity({});
	for (auto& listener : m_EntitySelectionListeners)
		listener(m_SelectedEntity);
}

void MegaEditor::EditorContext::AddEntitySelectionListener(std::function<void(Mega::Entity)> listener)
{
	m_EntitySelectionListeners.push_back(listener);
}

void MegaEditor::EditorContext::SetCurrentScene(Ref<Mega::Scene>& scene)
{
	SetSelectedEntity({});
	m_CurrentScene = scene;
	for (auto& listener : m_SceneChangeListeners)
		listener(m_CurrentScene);
}

void MegaEditor::EditorContext::AddSceneChangeListener(std::function<void(const Ref<Mega::Scene>&)> listener)
{
	m_SceneChangeListeners.push_back(listener);
}

void MegaEditor::EditorContext::SetSelectedDirectory(const fs::path& directory)
{
	m_SelectedDirectory = directory;
	for (auto& listener : m_DirectorySelectionListeners)
		listener(m_SelectedDirectory);
}

void MegaEditor::EditorContext::DeselectDirectory(const fs::path& directory)
{
	SetSelectedDirectory({});
	for (auto& listener : m_DirectorySelectionListeners)
		listener(m_SelectedDirectory);
}

void MegaEditor::EditorContext::AddDirectorySelectionListener(std::function<void(const fs::path& directory)> listener)
{
	m_DirectorySelectionListeners.push_back(listener);

}
