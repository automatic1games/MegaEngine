#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"
#include "Rendering/Buffers/VertexArray.h"
#include "Rendering/Buffers/VertexBuffer.h"
#include "Rendering/Buffers/IndexBuffer.h"
#include "Rendering/Materials/Texture.h"
#include "Rendering/Materials/Shader.h"

namespace Mega {

	class MEGA_API Sky : public RefCounted
	{
    public:
        Sky(const Ref<Texture>& hdriTexture, uint environmentResolution = 512, uint irradianceResolution = 32);
        void SetHDRI(const Ref<Texture>& texture);
        void Invalidate() { m_Dirty = true; }
        bool IsDirty() const { return m_Dirty; }
        void Generate(const Ref<Shader>& conversionShader, const Ref<Shader>& irradianceShader);
        void Render(const Ref<Shader>& skyShader, const Mat4x4& view, const Mat4x4& projection);
        const Ref<Texture>& GetHDRI() const { return m_HDRITexture; }
        const Ref<Texture>& GetEnvironmentMap() const { return m_EnvironmentMap; }
        const Ref<Texture>& GetIrradianceMap() const { return m_IrradianceMap; }

    private:
        enum class CaptureSource { Texture2D, Cubemap };
        void CreateGeometry();
        void CaptureCubemap(const Ref<Shader>& shader, const Ref<Texture>& source, const Ref<Texture>& destination, uint resolution, 
            const char* samplerName, CaptureSource sourceType);

    private:
        Ref<VertexArray> m_VAO;
        Ref<VertexBuffer> m_VBO;
        Ref<IndexBuffer> m_IBO;
        Ref<Texture> m_HDRITexture, m_EnvironmentMap, m_IrradianceMap;
        uint32_t m_EnvironmentResolution, m_IrradianceResolution;
        bool m_Dirty = true;
	};
}