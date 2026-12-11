#include "Mega.h"
#include "Input/Input.h"
#include "Scene/Scene.h"
#include "Scene/Entity.h"
#include "Components/Components.h"
#include "FileSystem/GamePaths.h"
#include "Rendering/Camera/PerspectiveCamera.h"
#include "Rendering/Renderer3D.h"
#include "Gameplay/Controllers/FreeFlyCameraController.h"

using namespace Mega;

class GameLayer : public Layer
{
public:
	Window& window = Application::Get().GetWindow();

	Entity characterEntity;
	Ref<StaticMesh> characterMesh = nullptr;
	Entity planeEntity;
	Ref<StaticMesh> planeMesh = nullptr;

	Entity light;
	Entity postProcess;

	Ref<Scene> testScene = CreateRef<Scene>();

	Ref<PerspectiveCamera> fpsCamera = nullptr;
	FreeFlyCameraController debugCameraController;
	 
	bool devMode = false;

	GameLayer() : Layer("Game")
	{
		
	}

	void OnAttach() override
	{
		fpsCamera = CreateRef<Mega::PerspectiveCamera>(60.0f, 16.0f / 9.0f, 0.01f, 1000.0f);
		debugCameraController.SetEnabled(false);

		Renderer3D::SetActiveViewMode(ViewMode::Lit);

		testScene->SetSceneName("TestScene");

		characterMesh = CreateRef<StaticMesh>(Assets::Get("Models/Character.glb").string());
		characterEntity = testScene->CreateEntity("Character");
		characterEntity.AddComponent<StaticMeshComponent>(characterMesh);

		planeMesh = CreateRef<StaticMesh>(Assets::Get("Models/SM_Plane.glb").string());
		planeEntity = testScene->CreateEntity("Plane");
		planeEntity.AddComponent<StaticMeshComponent>(planeMesh);

		light = testScene->CreateEntity("Light");
		light.AddComponent<DirectionalLightComponent>();

		postProcess = testScene->CreateEntity("Post Process");
		postProcess.AddComponent<PostProcessComponent>();
		postProcess.GetComponent<PostProcessComponent>().EnableFXAA = true;

		testScene->SaveScene(Assets::Get("Levels/TestLevel.mscene").string());
	}

	void OnUpdate(float deltaTime) override
	{
		if (!window.IsFocused() || Input::IsKeyDown(FBK_KEY_ESCAPE))
		{
			if (window.IsCursorLocked())
			{
				window.SetCursorLocked(false);
				Input::ResetMouseDelta();
			}
		}
		else if (Input::IsMouseButtonClicked(FBK_MOUSE_BUTTON_LEFT))
		{
			if (!window.IsCursorLocked())
			{
				window.SetCursorLocked(true);
				Input::ResetMouseDelta();
			}
		}

		debugCameraController.SetEnabled(window.IsFocused() && window.IsCursorLocked());
		debugCameraController.OnUpdate(*fpsCamera, deltaTime);

		if (Input::IsKeyDown(FBK_KEY_ARROW_RIGHT))
		{
			characterEntity.GetComponent<TransformComponent>().Position.x += 4.0f * deltaTime;
		}
		if (Input::IsKeyDown(FBK_KEY_ARROW_LEFT))
		{
			characterEntity.GetComponent<TransformComponent>().Position.x -= 4.0f * deltaTime;
		}
		if (Input::IsKeyDown(FBK_KEY_ARROW_UP))
		{
			characterEntity.GetComponent<TransformComponent>().Position.z += 4.0f * deltaTime;
		}
		if (Input::IsKeyDown(FBK_KEY_ARROW_DOWN))
		{
			characterEntity.GetComponent<TransformComponent>().Position.z -= 4.0f * deltaTime;
		}
		if (Input::IsKeyDown(FBK_KEY_SPACE))
		{
			characterEntity.GetComponent<TransformComponent>().Position.y += 4.0f * deltaTime;
		}
		if (Input::IsKeyDown(FBK_KEY_LCTRL))
		{
			characterEntity.GetComponent<TransformComponent>().Position.y -= 4.0f * deltaTime;
		}

		if (Input::IsKeyDown(FBK_KEY_LALT) && Input::IsKeyClicked(FBK_KEY_D))
		{
			devMode = !devMode;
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

	void OnDetach() override
	{
		ME_WARN("Application has shutdown!");
	}

	void OnImGuiRender() override
	{
		ImGui::Begin("Test Dev Window", &devMode);

		ImGui::Text("This is test dev mode window");

		ImGui::End();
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