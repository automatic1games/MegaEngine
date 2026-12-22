#include "Mega.h"
#include "Input/Input.h"
#include "Scene/Scene.h"
#include "Scene/Entity.h"
#include "Components/Components.h"
#include "FileSystem/GamePaths.h"
#include "Rendering/Camera/PerspectiveCamera.h"
#include "Rendering/Renderer3D.h"
#include "Gameplay/Controllers/FreeFlyCameraController.h"
#include "DevTools/GameContext.h"
#include "DevTools/SceneHierarchy.h"
#include "DevTools/Gizmos.h"

using namespace Mega;

class GameLayer : public Layer
{
public:
	Window& window = Application::Get().GetWindow();

	Entity characterEntity;
	Ref<StaticMesh> characterMesh = nullptr;
	Ref<BoxCollider> characterCollider = nullptr;

	Entity planeEntity;
	Ref<StaticMesh> planeMesh = nullptr;
	Ref<BoxCollider> planeCollider = nullptr;

	Entity doorEntity;
	Ref<StaticMesh> doorMesh = nullptr;

	Entity light;
	Entity postProcess;

	Ref<Scene> testScene = CreateRef<Scene>();

	Ref<PerspectiveCamera> fpsCamera = nullptr;
	FreeFlyCameraController debugCameraController;

	Ref<Texture> hdri;
	Ref<Sky> sky;


	bool showDevTools = false;
	Dev::GameContext gameContext;
	Dev::SceneHierarchy sceneHierarchy;
	Dev::Gizmos gizmos;

	GameLayer() : Layer("Game"), sceneHierarchy("Scene", gameContext), gizmos(gameContext)
	{
		
	}

	static void BindGameImGuiContext()
	{
		ImGuiMemAllocFunc alloc = nullptr;
		ImGuiMemFreeFunc free = nullptr;
		void* userData = nullptr;

		ImGuiContext* context = Application::Get().GetImGuiContext(alloc, free, userData);

		IM_ASSERT(context != nullptr);

		ImGui::SetAllocatorFunctions(alloc, free, userData);
		ImGui::SetCurrentContext(context);

		IM_ASSERT(ImGui::GetCurrentContext() == context);
	}

	void OnAttach() override
	{
		BindGameImGuiContext();

		fpsCamera = CreateRef<Mega::PerspectiveCamera>(60.0f, 16.0f / 9.0f, 0.01f, 1000.0f);
		debugCameraController.SetEnabled(false);

		Renderer3D::SetActiveViewMode(ViewMode::Lit);

		testScene->SetSceneName("TestScene");

		characterMesh = CreateRef<StaticMesh>(Assets::Get("Models/Character.glb").string());
		characterEntity = testScene->CreateEntity("Character");
		characterEntity.AddComponent<StaticMeshComponent>(characterMesh);
		characterCollider = CreateRef<BoxCollider>();
		characterCollider->CreateBoxCollider(characterEntity.GetComponent<TransformComponent>(), { 0.5f, 0.5f, 0.5f }, JPH::EMotionType::Kinematic);
		characterEntity.AddComponent<BoxColliderComponent>(characterCollider);

		planeMesh = CreateRef<StaticMesh>(Assets::Get("Models/SM_Plane.glb").string());
		planeEntity = testScene->CreateEntity("Plane");
		planeEntity.AddComponent<StaticMeshComponent>(planeMesh);
		planeEntity.GetComponent<TransformComponent>().Scale.x = 5.0f;
		planeEntity.GetComponent<TransformComponent>().Scale.z = 5.0f;
		planeCollider = CreateRef<BoxCollider>();
		planeCollider->CreateBoxCollider(planeEntity.GetComponent<TransformComponent>(), { 1.0f, 1.0f, 1.0f }, JPH::EMotionType::Static);
		planeEntity.AddComponent<BoxColliderComponent>(planeCollider);

		doorMesh = CreateRef<StaticMesh>(Assets::Get("Models/SM_Door.glb").string());
		doorEntity = testScene->CreateEntity("Arena");
		doorEntity.AddComponent<StaticMeshComponent>(doorMesh);
		doorEntity.GetComponent<TransformComponent>().Position.x += 2.0f;
		doorEntity.GetComponent<TransformComponent>().Position.y += 1.0f;

		light = testScene->CreateEntity("Light");
		light.AddComponent<DirectionalLightComponent>();

		postProcess = testScene->CreateEntity("Post Process");
		postProcess.AddComponent<PostProcessComponent>();
		postProcess.GetComponent<PostProcessComponent>().EnableFXAA = true;

		hdri = Mega::Texture::Create(Assets::Get("Sky/HDRI_Cloudy_Sky.hdr").string());
		sky = CreateRef<Mega::Sky>(hdri, 512, 32);
		Renderer3D::SetSky(sky);

		testScene->SaveScene(Assets::Get("Levels/TestLevel.mscene").string());

		gameContext.SetCurrentScene(testScene);
	}

	void OnUpdate(float deltaTime) override
	{
		if (Input::IsKeyClicked(MK_KEY_F1))
		{
			if (!showDevTools)
			{
				showDevTools = true;
				window.SetCursorLocked(false);
				Input::ResetMouseDelta();
			}
			else
			{
				showDevTools = false;
				window.SetCursorLocked(true);
				Input::ResetMouseDelta();
			}
		}

		if (!window.IsFocused() || Input::IsKeyDown(MK_KEY_ESCAPE))
		{
			if (window.IsCursorLocked())
			{
				window.SetCursorLocked(false);
				Input::ResetMouseDelta();
				debugCameraController.SetEnabled(false);
			}
		}
		else if (Input::IsMouseButtonClicked(MK_MOUSE_BUTTON_LEFT) && !showDevTools)
		{
			if (!window.IsCursorLocked())
			{
				window.SetCursorLocked(true);
				Input::ResetMouseDelta();
				debugCameraController.SetEnabled(true);
			}
		}

		debugCameraController.SetEnabled(window.IsFocused() && window.IsCursorLocked());
		debugCameraController.OnUpdate(*fpsCamera, deltaTime);

		if (Input::IsKeyDown(MK_KEY_ARROW_RIGHT))
		{
			characterEntity.GetComponent<TransformComponent>().Position.x += 4.0f * deltaTime;
		}
		if (Input::IsKeyDown(MK_KEY_ARROW_LEFT))
		{
			characterEntity.GetComponent<TransformComponent>().Position.x -= 4.0f * deltaTime;
		}
		if (Input::IsKeyDown(MK_KEY_ARROW_UP))
		{
			characterEntity.GetComponent<TransformComponent>().Position.z += 4.0f * deltaTime;
		}
		if (Input::IsKeyDown(MK_KEY_ARROW_DOWN))
		{
			characterEntity.GetComponent<TransformComponent>().Position.z -= 4.0f * deltaTime;
		}
		if (Input::IsKeyDown(MK_KEY_SPACE))
		{
			characterEntity.GetComponent<TransformComponent>().Position.y += 4.0f * deltaTime;
		}
		if (Input::IsKeyDown(MK_KEY_LCTRL))
		{
			characterEntity.GetComponent<TransformComponent>().Position.y -= 4.0f * deltaTime;
		}

		if (Input::IsKeyClicked(MK_KEY_E))
		{
			
		}
	}

	void OnPhysicsUpdate(float deltaTime) override
	{
		testScene->OnPhysicsUpdate(deltaTime);
	}

	void OnRender(float deltaTime) override
	{	
		const uint width = window.GetFramebufferWidth();
		const uint height = window.GetFramebufferHeight();

		if (width == 0 || height == 0)
			return;

		if (width <= 0 || height <= 0)
			return;

		Renderer3D::OnViewportResize(width, height);

		fpsCamera->SetAspectRatio(static_cast<float>(width) / static_cast<float>(height));

		Renderer3D::BeginScene(*fpsCamera, light.GetComponent<DirectionalLightComponent>());
		testScene->OnRender(deltaTime);
		Renderer3D::EndScene();

		Renderer3D::Present(width, height);
	}

	void OnImGuiRender() override
	{
		if (!showDevTools)
			return;

		static bool showHierarchy = false;
		ImGui::SetNextWindowSize(ImVec2(360, 220), ImGuiCond_FirstUseEver);
		if (ImGui::Begin("MegaEngine | Developer Tools", &showDevTools))
		{
			if (ImGui::Button("Hierarchy"))
			{
				showHierarchy = true;
			}
		}
		ImGui::End();

		if (showHierarchy)
		{
			sceneHierarchy.Render(&showHierarchy);
		}

		gizmos.Render(fpsCamera->GetViewMatrix(), fpsCamera->GetPerspective(), window.GetWindowSize());
	}

	void OnDetach() override
	{
		ME_WARN("Application has shutdown!");
	}
};

class Game : public Application
{
public:

	Game()
	{
		PushLayer(new GameLayer());
	}
	
	~Game()
	{
		
	}
};

Application* Mega::CreateApp()
{
	return new Game;
}