#pragma once

#include "Layers/Layer.h"
#include "Panels/AssetBrowser.h"
#include "Panels/PropertiesPanel.h"
#include "UI/MenuBar.h"
#include "Panels/ConsolePanel.h"
#include "Panels/ViewportPanel.h"
#include "Panels/HierarchyPanel.h"
#include "Panels/StatsPanel.h"
#include "Rendering/Camera/PerspectiveCamera.h"
#include "Scene/Entity.h"
#include "EditorContext.h"
#include "Components/CoreComponents.h"
#include "Components/LightComponents.h"
#include "Components/RenderComponents.h"
#include "Components/AnimationComponents.h"

#include "imgui.h"

namespace MegaEditor {

	class EditorViewport : public Mega::Layer
	{
	public:
		EditorViewport();
		~EditorViewport();

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate(float deltaTime) override;
		virtual void OnPhysicsUpdate(float deltaTime) override;
		virtual void OnRender(float deltaTime) override;
		virtual void OnEditorUIRender() override;
		virtual void OnEvent(Mega::Event& event) override;

 
	private:
		ImGuiIO* io;
		EditorContext m_EditorContext;
		ImGuiWindowFlags m_WindowFlags;
		ImGuiDockNodeFlags m_DockNodeFlags;
		String m_EditorIni;

		AssetBrowser m_AssetBrowser;
		PropertiesPanel m_PropertiesPanel;
		MenuBar m_MenuBar;
		ConsolePanel m_ConsolePanel;
		ViewportPanel m_ViewportPanel;
		HierarchyPanel m_HierarchyPanel;
		StatsPanel m_StatsPanel;

		Ref<Mega::PerspectiveCamera> m_EditorCamera;

		Mega::Entity m_JerrycanEntity{};
		Ref<Mega::Material> m_JerrycanMaterial;
		Ref<Mega::StaticMesh> m_JerrycanMesh;

		Mega::Entity m_GunEntity{};
		Ref<Mega::Material> m_GunMaterial;
		Ref<Mega::StaticMesh> m_GunMesh;

		Mega::Entity m_RifleEntity{};
		Ref<Mega::Material> m_RifleMaterial;
		Ref<Mega::Material> m_RifleMaterialMag;
		Ref<Mega::StaticMesh> m_RifleMesh;
	};
}