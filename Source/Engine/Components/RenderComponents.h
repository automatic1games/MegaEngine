#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"
#include "Rendering/Geometry/Mesh.h"
#include "Rendering/Materials/Material.h"
#include "Rendering/Geometry/StaticMesh.h"
#include "Rendering/Environment/Skybox.h"

struct MeshComponent
{
	Ref<Mega::Mesh> Mesh;

	MeshComponent() = default;
	MeshComponent(const MeshComponent&) = default;
	MeshComponent(const Ref<Mega::Mesh>& mesh)
		: Mesh(mesh)
	{
	}

	MeshComponent(const std::vector<Mega::Vertex>& vertices, const std::vector<uint32_t>& indices)
		: Mesh(CreateRef<Mega::Mesh>(vertices, indices))
	{
	}
};

struct MaterialComponent
{
	Ref<Mega::Material> Material;

	MaterialComponent() = default;
	MaterialComponent(const MaterialComponent&) = default;
	MaterialComponent(const Ref<Mega::Material>& material)
		: Material(material)
	{
	}
};

struct StaticMeshComponent
{
	Ref<Mega::StaticMesh> StaticMesh;

	StaticMeshComponent() = default;
	StaticMeshComponent(const StaticMeshComponent&) = default;
	StaticMeshComponent(const Ref<Mega::StaticMesh>& staticMesh)
		: StaticMesh(staticMesh)
	{
	}
};

struct SkyboxComponent
{
	Ref<Mega::Skybox> Skybox;

	SkyboxComponent() = default;
	SkyboxComponent(const SkyboxComponent&) = default;
	SkyboxComponent(const Ref<Mega::Skybox>& skybox)
		: Skybox(skybox)
	{
	}
};

struct PostProcessComponent
{
	// Color Grading
	float Gamma = 1.5f;
	float Contrast = 1.0f;
	float Saturation = 1.0f;
	float Gain = 1.0f;
	float Temperature = 6500.0f;
	float Tint = 0.0f;

	// Lens
	float BloomIntensity = 0.75f;
	float Exposure = 1.0f;
	float VignetteIntensity = 0.4f;
	float Sharpen = 0.0f;
	float ChromaticAbberrationIntensity = 0.0f;

	// Film
	float Slope = 0.9f;
	float Toe = 0.5f;

	// Rendering Features
	int AmbientOcclusionKernelSize = 64;
	float AmbientOcclusionIntensity = 0.5f;
	float AmbientOcclusionRadius = 0.5f;
	float AmbientOcclusionBias = 0.025f;
	bool EnableSSAO = true;
	bool EnableFXAA = true;
	float MotionBlurIntensity = 0.5f;

	bool InfiniteExtent = true;

	PostProcessComponent() = default;
	PostProcessComponent(const PostProcessComponent&) = default;
	PostProcessComponent(float gamma, float contrast, float saturation, float gain, float temperature, float tint, float bloomIntensity,
		float exposure, float vignetteIntensity, float sharpen, float chromaticAbberrationIntensity, float slope, float toe,
		int ambientOcclusionKernelSize, float ambientOcclusionIntensity, float ambientOcclusionRadius, float ambientOcclusionBias, bool enableSSAO, 
		bool enableFXAA, float motionBlurIntensity, bool infiniteExtent) : Gamma(gamma), Contrast(contrast), Saturation(saturation), Gain(gain), Temperature(temperature), 
		Tint(tint), BloomIntensity(bloomIntensity), Exposure(exposure), VignetteIntensity(vignetteIntensity), Sharpen(sharpen),
		ChromaticAbberrationIntensity(chromaticAbberrationIntensity), Slope(slope), Toe(toe), AmbientOcclusionKernelSize(ambientOcclusionKernelSize),
		AmbientOcclusionIntensity(ambientOcclusionIntensity), AmbientOcclusionRadius(ambientOcclusionRadius), AmbientOcclusionBias(ambientOcclusionBias),
		EnableSSAO(enableSSAO), EnableFXAA(enableFXAA), MotionBlurIntensity(motionBlurIntensity), InfiniteExtent(infiniteExtent)
	{
	};
};