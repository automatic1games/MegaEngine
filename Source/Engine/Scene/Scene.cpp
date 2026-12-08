#include "Scene.h"
#include "Components/CoreComponents.h"
#include "Components/RenderComponents.h"
#include "Components/AnimationComponents.h"
#include "Components/PhysicsComponents.h"
#include "Rendering/Renderer3D.h"
#include "Physics/Physics3D.h"
#include "Serialization/SceneSerializer.h"
#include "Entity.h"

#include <cereal/archives/binary.hpp>

namespace Mega {

	namespace {
		constexpr std::uint32_t SceneBinaryMagic = 0x43534C49u; // "ILSC"
		constexpr std::uint32_t SceneBinaryVersion = 1u;

		struct GeometryBounds
		{
			Vector3 Min{ 0.0f, 0.0f, 0.0f };
			Vector3 Max{ 0.0f, 0.0f, 0.0f };
			bool IsValid = false;
		};

		void IncludeMesh(GeometryBounds& bounds, const Ref<Mesh>& mesh)
		{
			if (!mesh || !mesh->HasBounds())
				return;

			if (!bounds.IsValid)
			{
				bounds.Min = mesh->GetBoundsMin();
				bounds.Max = mesh->GetBoundsMax();
				bounds.IsValid = true;
				return;
			}

			const Vector3& min = mesh->GetBoundsMin();
			const Vector3& max = mesh->GetBoundsMax();
			bounds.Min.x = std::min(bounds.Min.x, min.x);
			bounds.Min.y = std::min(bounds.Min.y, min.y);
			bounds.Min.z = std::min(bounds.Min.z, min.z);
			bounds.Max.x = std::max(bounds.Max.x, max.x);
			bounds.Max.y = std::max(bounds.Max.y, max.y);
			bounds.Max.z = std::max(bounds.Max.z, max.z);
		}

		GeometryBounds GetEntityGeometryBounds(entt::registry& registry, entt::entity entity)
		{
			GeometryBounds bounds;
			if (const auto* mesh = registry.try_get<MeshComponent>(entity))
				IncludeMesh(bounds, mesh->Mesh);

			if (const auto* staticMesh = registry.try_get<StaticMeshComponent>(entity))
			{
				if (staticMesh->StaticMesh)
				{
					for (const auto& submesh : staticMesh->StaticMesh->GetMeshes())
						IncludeMesh(bounds, submesh);
				}
			}

			if (!bounds.IsValid)
			{
				bounds.Min = { -0.5f, -0.5f, -0.5f };
				bounds.Max = { 0.5f, 0.5f, 0.5f };
				bounds.IsValid = true;
			}
			return bounds;
		}

		void UpdateEntityBoxCollider(entt::registry& registry, entt::entity entity, const TransformComponent& transform, BoxColliderComponent& component)
		{
			if (!component.Collider)
				component.Collider = CreateRef<BoxCollider>();

			const GeometryBounds bounds = GetEntityGeometryBounds(registry, entity);
			const Vector3 meshSize = bounds.Max - bounds.Min;
			const Vector3 meshCenter = (bounds.Min + bounds.Max) * 0.5f;

			const Vector3 rawSize{
				meshSize.x * component.Size.x,
				meshSize.y * component.Size.y,
				meshSize.z * component.Size.z
			};
			const Vector3 localCenter = meshCenter + component.Position;

			if (!component.Collider->IsValid() && Physics3D::IsInitialized())
				component.Collider->CreateBoxCollider(transform, rawSize, component.MotionType);

			component.Collider->UpdateLocalBox(transform, rawSize, localCenter, component.Rotation);
		}
	}

	Scene::Scene()
	{
		m_Registry.on_construct<BoxColliderComponent>().connect<&Scene::OnBoxColliderAdded>(*this);
		m_Registry.on_destroy<BoxColliderComponent>().connect<&Scene::OnBoxColliderRemoved>(*this);
	}

	Scene::~Scene()
	{

	}


	Entity Scene::CreateEntity()
	{
		Entity entity = { m_Registry.create(), this };
		return entity;
	}

	Entity Scene::CreateEntity(const String& name)
	{
		Entity entity = { m_Registry.create(), this };
		entity.AddComponent<IdComponent>();
		entity.AddComponent<TransformComponent>();
		auto& tag = entity.AddComponent<TagComponent>();

		if (name.empty())
			tag.Tag = m_DefaultEntityTag;
		else
			tag.Tag = name;

		return entity;
	}

	void Scene::DestroyEntity(Entity entity)
	{
		if (entity)
		{
			if (entity.HasComponent<PointLightComponent>())
			{
				Renderer3D::DestroyPointLight(entity.GetHandle());
			}

			if (entity.HasComponent<SpotLightComponent>())
			{
				Renderer3D::DestroySpotLight(entity.GetHandle());
			}

			m_Registry.destroy(entity.GetHandle());
		}
	}

	void Scene::OnUpdate(float deltaTime)
	{
		
	}

	void Scene::OnPhysicsUpdate(float deltaTime)
	{
		auto view = m_Registry.view<TransformComponent, BoxColliderComponent>();

		for (auto&& [entity, transform, boxCollider] : view.each())
			UpdateEntityBoxCollider(m_Registry, entity, transform, boxCollider);

		const int steps = Physics3D::Update(deltaTime, [&](float fixedDt) {
			for (auto&& [entity, transform, boxCollider] : view.each())
			{
				if (!boxCollider.Collider)
					continue;

				boxCollider.Collider->SyncToPhysics(transform, fixedDt);
			}
		});

		if (steps == 0)
			return;

		for (auto&& [entity, transform, boxCollider] : view.each())
		{
			if (!boxCollider.Collider)
				continue;

			boxCollider.Collider->SyncFromPhysics(transform);
		}
	}

	void Scene::OnRender(float deltaTime)
	{
		for (auto&& [entity, transform, mesh, material] : m_Registry.view<TransformComponent, MeshComponent, MaterialComponent>().each())
		{
			Renderer3D::SubmitMesh(mesh.Mesh, material.Material, transform);
		}

		for (auto&& [entity, transform, staticMesh] : m_Registry.view<TransformComponent, StaticMeshComponent>().each())
		{
			const auto& meshes = staticMesh.StaticMesh->GetMeshes();
			const auto& materials = staticMesh.StaticMesh->GetMaterials();

			for (size_t i = 0; i < meshes.size(); i++)
			{
				Renderer3D::SubmitMesh(meshes[i], materials[i], transform);
			}
				}

		for (auto&& [entity, transform, staticMesh, animator] : m_Registry.view<TransformComponent, StaticMeshComponent, AnimatorComponent>().each())
				{
			animator.Animator->Update(deltaTime);
			const auto& meshes = staticMesh.StaticMesh->GetMeshes();
			const auto& materials = staticMesh.StaticMesh->GetMaterials();

			for (size_t i = 0; i < meshes.size(); i++)
			{
				Renderer3D::SubmitMesh(meshes[i], materials[i], transform, animator.Animator);
			}
		}

		for (auto&& [entity, skybox] : m_Registry.view<SkyboxComponent>().each())
		{
			Renderer3D::DrawSkybox(skybox.Skybox);
		}

		for (auto&& [entity, transform, boxCollider] : m_Registry.view<TransformComponent, BoxColliderComponent>().each())
		{
			UpdateEntityBoxCollider(m_Registry, entity, transform, boxCollider);

			if (boxCollider.Collider && boxCollider.Collider->GetEnableComponentEdit())
				Renderer3D::SubmitDebugBox(boxCollider.Collider->GetDebugTransform(transform));
		}
	}

	void Scene::OnBoxColliderAdded(entt::registry& registry, entt::entity entity)
	{
		auto& boxCollider = registry.get<BoxColliderComponent>(entity);

		if (auto* transform = registry.try_get<TransformComponent>(entity))
			UpdateEntityBoxCollider(registry, entity, *transform, boxCollider);
	}

	void Scene::OnBoxColliderRemoved(entt::registry& registry, entt::entity entity)
	{
		auto& boxCollider = registry.get<BoxColliderComponent>(entity);
		if (boxCollider.Collider)
			boxCollider.Collider->Destroy();
	}

	void Scene::SaveScene(const String& filename)
	{
		std::ofstream file(filename, std::ios::binary | std::ios::trunc);
		if (!file.is_open())
		{
			ME_CORE_ERROR("Error: Could not open file for writing: {0}", filename);
			return;
		}

		try
		{
			{
				cereal::BinaryOutputArchive archive(file);
				archive(SceneBinaryMagic, SceneBinaryVersion, *this);
			}
			file.flush();
			if (!file)
				throw std::runtime_error("Failed to write binary scene data");

			ME_CORE_TRACE("Scene successfully saved to: {0}", filename);
		}
		catch (const std::exception& e)
		{
			ME_CORE_ERROR("Failed to save scene '{0}': {1}", filename, e.what());
		}
	}
	Ref<Scene> Scene::LoadScene(const String& filename)
	{
		std::ifstream file(filename, std::ios::binary);
		if (!file.is_open())
		{
			ME_CORE_ERROR("Error: Could not open file for reading: {0} (errno: {1} - {2})",
				filename, errno, strerror(errno));
			return nullptr;
		}

		try
		{
			cereal::BinaryInputArchive archive(file);
			std::uint32_t magic = 0;
			std::uint32_t version = 0;
			archive(magic, version);

			if (magic != SceneBinaryMagic)
				throw std::runtime_error("Invalid binary scene header (is this a JSON scene?)");
			if (version != SceneBinaryVersion)
				throw std::runtime_error("Unsupported binary scene version");

			Ref<Scene> scene = CreateRef<Scene>();
			archive(*scene);
			ME_CORE_TRACE("Successfully loaded scene: {0}", filename);
			return scene;
		}
		catch (const std::exception& e)
		{
			ME_CORE_ERROR("Failed to load scene '{0}': {1}", filename, e.what());
			return nullptr;
		}
	}
}