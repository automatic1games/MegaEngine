#pragma once

#include "Components/Components.h"
#include "FileSystem/EnginePaths.h"

#include <cereal/cereal.hpp>
#include <cereal/types/string.hpp>
#include <cereal/types/vector.hpp>

namespace cereal {

    template<class Archive>
    void serialize(Archive& ar, Vector2& v)
    {
        ar(v.x, v.y);
    }

    template<class Archive>
    void serialize(Archive& ar, Vector3& v)
    {
        ar(v.x, v.y, v.z);
    }

    template<class Archive>
    void serialize(Archive& ar, Vector4& v)
    {
        ar(v.r, v.g, v.b, v.a);
    }

    template<class Archive>
    void serialize(Archive& ar, TransformComponent& transform)
    {
        ar(transform.Position, transform.Rotation, transform.Scale);
    }

    template<class Archive>
    void serialize(Archive& ar, TagComponent& tag)
    {
        ar(tag.Tag);
    }

    // SkyboxComponent was disabled (#if 0) in the JSON serializer, so it
    // remains intentionally excluded from the binary scene format.

    template<class Archive>
    void save(Archive& ar, const DirectionalLightComponent& dlc)
    {
        ar(dlc.Direction, dlc.Color, dlc.Intensity);
    }

    template<class Archive>
    void load(Archive& ar, DirectionalLightComponent& dlc)
    {
        ar(dlc.Direction, dlc.Color, dlc.Intensity);
        Mega::Renderer3D::SetDirectionalLight(dlc);
    }

    template<class Archive>
    void serialize(Archive& ar, PointLightComponent& plc)
    {
        ar(plc.Position, plc.Color, plc.Intensity,
            plc.Constant, plc.Linear, plc.Quadratic);
    }

    template<class Archive>
    void serialize(Archive& ar, SpotLightComponent& slc)
    {
        ar(slc.Position, slc.Direction, slc.Color,
            slc.Constant, slc.Linear, slc.Quadratic,
            slc.CutOff, slc.OuterCutOff);
    }

    // Serialize a texture by path, NOT by serializing the Ref itself.
    template<class Archive>
    void save(Archive& ar, const Ref<Mega::Texture>& texture)
    {
        const bool present = static_cast<bool>(texture);
        ar(present);
        if (present)
            ar(texture->GetTexturePath());
    }

    template<class Archive>
    void load(Archive& ar, Ref<Mega::Texture>& texture)
    {
        bool present = false;
        ar(present);
        if (!present)
        {
            texture = nullptr;
            return;
        }

        String path;
        ar(path);
        texture = Mega::Texture::Create(path);
    }

    template<class Archive>
    void save(Archive& ar, const Ref<Mega::Material>& mat)
    {
        const bool present = static_cast<bool>(mat);
        ar(present);
        if (!present)
            return;

        ar(mat->GetDiffuse(), mat->GetRoughness(), mat->GetMetallic(),
            mat->GetNormal(), mat->GetDiffuseColor(),
            mat->GetRoughnessValue(), mat->GetMetallicValue());
    }

    template<class Archive>
    void load(Archive& ar, Ref<Mega::Material>& mat)
    {
        bool present = false;
        ar(present);
        if (!present)
        {
            mat = nullptr;
            return;
        }

        Ref<Mega::Texture> diffuse;
        Ref<Mega::Texture> roughness;
        Ref<Mega::Texture> metallic;
        Ref<Mega::Texture> normal;
        Vector4 diffuseColor{};
        float roughnessValue = 0.0f;
        float metallicValue = 0.0f;

        ar(diffuse, roughness, metallic, normal,
            diffuseColor, roughnessValue, metallicValue);

        mat = CreateRef<Mega::Material>();
        if (diffuse)
            mat->SetDiffuseTexture(diffuse);
        else
            mat->SetDiffuseColor(diffuseColor);

        if (roughness)
            mat->SetRoughnessTexture(roughness);
        else
            mat->SetRoughnessValue(roughnessValue);

        if (metallic)
            mat->SetMetallicTexture(metallic);
        else
            mat->SetMetallicValue(metallicValue);

        if (normal)
            mat->SetNormalTexture(normal);
    }

    template<class Archive>
    void save(Archive& ar, const StaticMeshComponent& mesh)
    {
        const bool present = static_cast<bool>(mesh.StaticMesh);
        ar(present);
        if (present)
            ar(mesh.StaticMesh->GetRelativePath(), mesh.StaticMesh->GetMaterials());
    }

    template<class Archive>
    void load(Archive& ar, StaticMeshComponent& mesh)
    {
        bool present = false;
        ar(present);
        if (!present)
        {
            mesh.StaticMesh = nullptr;
            return;
        }

        String path;
        std::vector<Ref<Mega::Material>> materials;
        ar(path, materials);

        mesh.StaticMesh = CreateRef<Mega::StaticMesh>(path);
        const std::size_t materialSlots = mesh.StaticMesh->GetMaterials().size();
        if (materials.size() < materialSlots)
            throw cereal::Exception("Static mesh has more material slots than the saved scene");

        for (std::size_t i = 0; i < materialSlots; ++i)
            mesh.StaticMesh->SetMaterial(i, materials[i]);
    }

    template<class Archive>
    void save(Archive& ar, const PostProcessComponent& ppc)
    {
        ar(ppc.Gamma, ppc.Contrast, ppc.Saturation, ppc.Gain,
            ppc.Temperature, ppc.Tint, ppc.BloomIntensity, ppc.Exposure,
            ppc.VignetteIntensity, ppc.Sharpen,
            ppc.ChromaticAbberrationIntensity, ppc.Slope, ppc.Toe,
            ppc.AmbientOcclusionKernelSize, ppc.AmbientOcclusionIntensity,
            ppc.AmbientOcclusionRadius, ppc.AmbientOcclusionBias,
            ppc.EnableSSAO, ppc.MotionBlurIntensity, ppc.InfiniteExtent);
    }

    template<class Archive>
    void load(Archive& ar, PostProcessComponent& ppc)
    {
        ar(ppc.Gamma, ppc.Contrast, ppc.Saturation, ppc.Gain,
            ppc.Temperature, ppc.Tint, ppc.BloomIntensity, ppc.Exposure,
            ppc.VignetteIntensity, ppc.Sharpen,
            ppc.ChromaticAbberrationIntensity, ppc.Slope, ppc.Toe,
            ppc.AmbientOcclusionKernelSize, ppc.AmbientOcclusionIntensity,
            ppc.AmbientOcclusionRadius, ppc.AmbientOcclusionBias,
            ppc.EnableSSAO, ppc.MotionBlurIntensity, ppc.InfiniteExtent);
        Mega::Renderer3D::SetPostProcessComponent(ppc);
    }

}