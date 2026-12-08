#include "Entity.h"

Mega::Entity::Entity()
{

}

Mega::Entity::Entity(entt::entity handle) : m_Handle(handle), m_Scene(nullptr)
{
}

Mega::Entity::Entity(entt::entity handle, Scene* scene) : m_Handle(handle), m_Scene(scene)
{
	
}