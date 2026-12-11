#include "GameContext.h"

Dev::GameContext::GameContext() : m_CurrentScene(CreateRef<Mega::Scene>())
{
}

void Dev::GameContext::SetSelectedEntity(Mega::Entity entity)
{
	m_SelectedEntity = entity;
	for (auto& listener : m_EntitySelectionListeners)
		listener(m_SelectedEntity);
}

void Dev::GameContext::DeselectEntity()
{
	SetSelectedEntity({});
	for (auto& listener : m_EntitySelectionListeners)
		listener(m_SelectedEntity);
}

void Dev::GameContext::AddEntitySelectionListener(std::function<void(Mega::Entity)> listener)
{
	m_EntitySelectionListeners.push_back(listener);
}

void Dev::GameContext::SetCurrentScene(Ref<Mega::Scene>& scene)
{
	SetSelectedEntity({});
	m_CurrentScene = scene;
	for (auto& listener : m_SceneChangeListeners)
		listener(m_CurrentScene);
}

void Dev::GameContext::AddSceneChangeListener(std::function<void(const Ref<Mega::Scene>&)> listener)
{
	m_SceneChangeListeners.push_back(listener);
}
