#include "ShadowMap.h"
#include "Rendering/Backends/OpenGL/OpenGLShadowMap.h"
#include "Rendering/RHI/RendererAPI.h"
#include "Utils/String.h"
#include "Utils/Assert.h"
#include "Math/Math.h"

#include <algorithm>
#include <cfloat>
#include <limits>


Ref<Mega::ShadowMap> Mega::ShadowMap::Create(uint resolution)
{
	switch (RendererAPI::GetAPI())
	{
	case RendererAPI::API::None:    ME_CORE_ASSERT_LOG("RendererAPI::None is not supported"); return nullptr;
	case RendererAPI::API::OpenGL:  return CreateRef<Mega::OpenGL::OpenGLShadowMap>(resolution);
	default:
		ME_CORE_ASSERT_LOG("Unknown RendererAPI!");
		return nullptr;
	}
}

void Mega::ShadowMap::SetShadowDistance(float distance)
{
	m_ShadowDistance = std::max(distance, 0.01f);
}

void Mega::ShadowMap::SetCasterPadding(float distance)
{
	m_CasterPadding = std::max(distance, 0.0f);
}

void Mega::ShadowMap::SetCascadeLevels()
{
	m_ShadowCascadeLevels.clear();
	m_ShadowCascadeLevels.reserve(CascadeCount);

	const float nearPlane = std::max(m_ShadowMapProps.NearPlane, 0.001f);
	const float cameraFar = m_ShadowMapProps.FarPlane > nearPlane ? m_ShadowMapProps.FarPlane : 1000.0f;
	const float farPlane = std::max(nearPlane + 0.01f, std::min(cameraFar, m_ShadowDistance));
	constexpr float lambda = 0.8f;

	for (uint i = 1; i <= CascadeCount; ++i)
	{
		const float t = static_cast<float>(i) / static_cast<float>(CascadeCount);
		const float logarithmic = nearPlane * std::pow(farPlane / nearPlane, t);
		const float uniform = nearPlane + (farPlane - nearPlane) * t;
		m_ShadowCascadeLevels.emplace_back(i == CascadeCount ? farPlane : uniform + lambda * (logarithmic - uniform));
	}
}

void Mega::ShadowMap::SetShadowMapProps(float fov, float nearPlane, float farPlane, float aspectRatio, const Mat4x4& viewMatrix, const Vector3& lightDir)
{
	m_ShadowMapProps.Fov = fov;
	m_ShadowMapProps.NearPlane = nearPlane;
	m_ShadowMapProps.FarPlane = farPlane;
	m_ShadowMapProps.AspectRatio = aspectRatio;
	m_ShadowMapProps.ViewMatrix = viewMatrix;
	m_ShadowMapProps.LightDir = lightDir;
	SetCascadeLevels();
}


std::vector<Mat4x4> Mega::ShadowMap::GetLightSpaceMatrices()
{
	SetCascadeLevels();
	size_t cascadeCount = m_ShadowCascadeLevels.size();
	std::vector<Mat4x4> ret;
	ret.reserve(cascadeCount);
	for (size_t i = 0; i < cascadeCount; i++)
	{
		float prevSplit = (i == 0) ? m_ShadowMapProps.NearPlane : m_ShadowCascadeLevels[i - 1];
		const float nextSplit = m_ShadowCascadeLevels[i];
		if (i > 0)
		{
			const float previousStart = i > 1 ? m_ShadowCascadeLevels[i - 2] : 0.0f;
			const float blendWidth = (prevSplit - previousStart) * CascadeBlendFraction;
			prevSplit = std::max(m_ShadowMapProps.NearPlane, prevSplit - blendWidth);
		}
		ret.emplace_back(GetLightSpaceMatrix(prevSplit, nextSplit, i));
	}
	return ret;
}

std::vector<Vector3> Mega::ShadowMap::GetFrustumCornersWorldSpace(const Mat4x4& projection, const Mat4x4& view)
{
	Mat4x4 inverse = glm::inverse(projection * view);

	std::vector<Vector3> corners;
	corners.reserve(8);
	for (int x = 0; x < 2; x++)
	{
		for (int y = 0; y < 2; y++)
		{
			for (int z = 0; z < 2; z++)
			{
				Vector4 pt = inverse * Vector4(
					2.0f * x - 1.0f,
					2.0f * y - 1.0f,
#ifdef GLM_FORCE_DEPTH_ZERO_TO_ONE
					static_cast<float>(z),
#else
					2.0f * z - 1.0f,
#endif
					1.0f
				);
				corners.emplace_back(Vector3(pt) / pt.w);
			}
		}
	}
	return corners;
}

Mat4x4 Mega::ShadowMap::GetLightSpaceMatrix(float nearPlane, float farPlane, size_t cascadeIndex)
{
	const auto proj = glm::perspective(glm::radians(m_ShadowMapProps.Fov),
		m_ShadowMapProps.AspectRatio, nearPlane, farPlane);
	const auto frustumCorners = GetFrustumCornersWorldSpace(proj, m_ShadowMapProps.ViewMatrix);

	Vector3 center(0.0f);
	for (const auto& corner : frustumCorners)
		center += corner;
	center /= static_cast<float>(frustumCorners.size());

	float radius = 0.0f;
	for (const auto& corner : frustumCorners)
		radius = std::max(radius, Mathf::Magnitude(corner - center));

	const float resolution = static_cast<float>(std::max(m_DepthMapResolution, 1u));
	const float guardTexels = 4.0f;
	radius /= std::max(1.0f - 2.0f * guardTexels / resolution, 0.5f);
	radius = std::max(std::ceil(radius * 16.0f) / 16.0f, 0.0625f);

	Vector3 lightDir = m_ShadowMapProps.LightDir;
	if (glm::dot(lightDir, lightDir) < 1e-8f)
		lightDir = Vector3(0.0f, -1.0f, 0.0f);

	lightDir = glm::normalize(lightDir);
	const Vector3 up = std::abs(glm::dot(lightDir, Vector3(0.0f, 1.0f, 0.0f))) > 0.99f ? Vector3(0.0f, 0.0f, 1.0f) : Vector3(0.0f, 1.0f, 0.0f);
	const Mat4x4 lightView = glm::lookAtRH(center - lightDir * (radius + m_CasterPadding + 1.0f), center, up);

	float minZ = std::numeric_limits<float>::max();
	float maxZ = std::numeric_limits<float>::lowest();
	for (const auto& corner : frustumCorners)
	{
		const float z = (lightView * Vector4(corner, 1.0f)).z;
		minZ = std::min(minZ, z);
		maxZ = std::max(maxZ, z);
	}
	const float lightNear = std::max(0.01f, -maxZ - m_CasterPadding);
	const float lightFar = std::max(lightNear + 0.01f, -minZ + 2.0f);

	Mat4x4 lightProjection = glm::orthoRH_ZO(-radius, radius, -radius, radius, lightFar, lightNear);

	const Mat4x4 shadowMatrix = lightProjection * lightView;
	const Vector4 shadowOrigin = (shadowMatrix * Vector4(0.0f, 0.0f, 0.0f, 1.0f)) * (resolution / 2.0f);
	const Vector4 offset = (glm::round(shadowOrigin) - shadowOrigin) * (2.0f / resolution);
	lightProjection[3][0] += offset.x;
	lightProjection[3][1] += offset.y;

	m_WorldTexelSizes[cascadeIndex] = 2.0f * radius / resolution;
	m_LightDepthRanges[cascadeIndex] = lightFar - lightNear;
	return lightProjection * lightView;
}