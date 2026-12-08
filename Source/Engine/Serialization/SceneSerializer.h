#pragma once

#include "Core/CoreMinimal.h"
#include "Scene/Scene.h"
#include "Scene/Entity.h"
#include "ComponentSerializer.h"

namespace Mega {
	namespace SceneBinary {
        constexpr std::uint8_t DirectionalLight = 1u << 0;
        constexpr std::uint8_t PointLight = 1u << 1;
        constexpr std::uint8_t SpotLight = 1u << 2;
        constexpr std::uint8_t StaticMesh = 1u << 3;
        constexpr std::uint8_t PostProcessing = 1u << 4;
        constexpr std::uint8_t KnownMask = DirectionalLight | PointLight | SpotLight | StaticMesh | PostProcessing;
	}
}

namespace cereal {

    template<class Archive>
    void save(Archive& ar, const Mega::Scene& scene)
    {
        ar(scene.GetSceneName());

        const auto& registry = scene.GetRegistry();
        auto view = registry.view<IdComponent>();
        std::uint64_t entityCount = 0;
        for (auto handle : view)
        {
            (void)handle;
            ++entityCount;
        }
        ar(entityCount);

        for (auto handle : view)
        {
            const uint64 id = registry.get<IdComponent>(handle).GetId();
            ar(id, registry.get<TagComponent>(handle).Tag, registry.get<TransformComponent>(handle));

            std::uint8_t mask = 0;
            if (registry.any_of<DirectionalLightComponent>(handle))
                mask |= Mega::SceneBinary::DirectionalLight;
            if (registry.any_of<PointLightComponent>(handle))
                mask |= Mega::SceneBinary::PointLight;
            if (registry.any_of<SpotLightComponent>(handle))
                mask |= Mega::SceneBinary::SpotLight;
            if (registry.any_of<StaticMeshComponent>(handle))
                mask |= Mega::SceneBinary::StaticMesh;
            if (registry.any_of<PostProcessComponent>(handle))
                mask |= Mega::SceneBinary::PostProcessing;
            ar(mask);

            if (mask & Mega::SceneBinary::DirectionalLight)
                ar(registry.get<DirectionalLightComponent>(handle));
            if (mask & Mega::SceneBinary::PointLight)
                ar(registry.get<PointLightComponent>(handle));
            if (mask & Mega::SceneBinary::SpotLight)
                ar(registry.get<SpotLightComponent>(handle));
            if (mask & Mega::SceneBinary::StaticMesh)
                ar(registry.get<StaticMeshComponent>(handle));
            if (mask & Mega::SceneBinary::PostProcessing)
                ar(registry.get<PostProcessComponent>(handle));
        }
    }

    template<class Archive>
    void load(Archive& ar, Mega::Scene& scene)
    {
        String name;
        std::uint64_t entityCount = 0;
        ar(name, entityCount);

        Mega::Renderer3D::ClearPointLights();
        scene.SetSceneName(name);

        for (std::uint64_t index = 0; index < entityCount; ++index)
        {
            uint64 id = 0;
            String tag;
            TransformComponent transform{};
            ar(id, tag, transform);

            Mega::Entity entity = scene.CreateEntity();
            entity.AddComponent<IdComponent>(Mega::UUID(id));
            entity.AddComponent<TagComponent>(tag);
            entity.AddComponent<TransformComponent>(transform);

            std::uint8_t mask = 0;
            ar(mask);
            if (mask & static_cast<std::uint8_t>(~Mega::SceneBinary::KnownMask))
                throw cereal::Exception("Unknown binary scene component flag");

            if (mask & Mega::SceneBinary::DirectionalLight)
            {
                DirectionalLightComponent value{};
                ar(value);
                entity.AddComponent<DirectionalLightComponent>(value);
            }
            if (mask & Mega::SceneBinary::PointLight)
            {
                PointLightComponent value{};
                ar(value);
                auto& light = entity.AddComponent<PointLightComponent>(value);
                Mega::Renderer3D::AddPointLight(entity.GetHandle(), light);
            }
            if (mask & Mega::SceneBinary::SpotLight)
            {
                SpotLightComponent value{};
                ar(value);
                entity.AddComponent<SpotLightComponent>(value);
            }
            if (mask & Mega::SceneBinary::StaticMesh)
            {
                StaticMeshComponent value{};
                ar(value);
                entity.AddComponent<StaticMeshComponent>(value);
            }
            if (mask & Mega::SceneBinary::PostProcessing)
            {
                PostProcessComponent value{};
                ar(value);
                entity.AddComponent<PostProcessComponent>(value);
            }
        }
    }

}