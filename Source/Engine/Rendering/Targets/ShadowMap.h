#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"

#include <array>

namespace Mega {

	struct ShadowMapProps
	{
		float Fov, NearPlane, FarPlane, AspectRatio;
		Mat4x4 ViewMatrix;
		Vector3 LightDir;

		ShadowMapProps() = default;
		ShadowMapProps(ShadowMapProps&) = default;
		ShadowMapProps(float fov, float nearPlane, float farPlane, float aspectRatio, const Mat4x4& viewMatrix, const Vector3& lightDir) :
			Fov(fov), NearPlane(nearPlane), FarPlane(farPlane), AspectRatio(aspectRatio), ViewMatrix(viewMatrix), LightDir(lightDir)
		{
		}
	};

	class MEGA_API ShadowMap : public RefCounted
	{
	public:
		static constexpr uint CascadeCount = 4;
		static constexpr float CascadeBlendFraction = 0.10f;

		virtual void BindShadowMap() = 0;
		virtual void UnbindShadowMap() = 0;
		virtual void ResizeFramebuffer(uint resolution) = 0;
		virtual uint GetDepthTexture() const = 0;
		static Ref<ShadowMap> Create(uint resolution);
		
		inline const std::vector<float>& GetCascadeLevels() const { return m_ShadowCascadeLevels; }
		inline const float GetWorldTexelSize() const { return m_WorldTexelSizes.back(); }
		inline const float GetLightDepthRange() const { return m_LightDepthRanges.back(); }
		void SetShadowDistance(float distance);
		void SetCasterPadding(float distance);
		void SetCascadeLevels();
		void SetShadowMapProps(float fov, float nearPlane, float farPlane, float aspectRatio, const Mat4x4& viewMatrix, const Vector3& lightDir);
		std::vector<Vector3> GetFrustumCornersWorldSpace(const Mat4x4& projection, const Mat4x4& view);
		std::vector<Mat4x4> GetLightSpaceMatrices();

	protected:
		ShadowMapProps m_ShadowMapProps;
		uint m_LightDepthMaps = 0;
		uint m_LightFBO = 0;
		uint m_DepthMapResolution = 8192;
		Mat4x4 m_LightSpaceMatrix = Mat4x4(1.0f);
		std::vector<float> m_ShadowCascadeLevels{};
		std::array<float, CascadeCount> m_WorldTexelSizes{};
		std::array<float, CascadeCount> m_LightDepthRanges{};
		float m_ShadowDistance = 100.0f;
		float m_CasterPadding = 200.0f;
		
	private:
		Mat4x4 GetLightSpaceMatrix(float nearPlane, float farPlane, size_t cascadeIndex);
	};
}