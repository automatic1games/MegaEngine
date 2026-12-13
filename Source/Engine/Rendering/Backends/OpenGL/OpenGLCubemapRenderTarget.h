#pragma once

#include "Rendering/Targets/CubemapRenderTarget.h"

namespace Mega
{
    class MEGA_API OpenGLCubemapRenderTarget final : public CubemapRenderTarget
    {
    public:
        explicit OpenGLCubemapRenderTarget(uint32_t resolution);
        ~OpenGLCubemapRenderTarget() override;
        OpenGLCubemapRenderTarget(const OpenGLCubemapRenderTarget&) = delete;
        OpenGLCubemapRenderTarget& operator=(const OpenGLCubemapRenderTarget&) = delete;

        void Begin() override;
        void End() noexcept override;
        void BindFace(const Texture& cubemap, CubemapFace face, uint32_t mipLevel = 0) override;
        void Clear() override;
    private:
        uint32_t m_Framebuffer = 0, m_DepthBuffer = 0, m_Resolution = 0;
        int m_PreviousFramebuffer = 0, m_PreviousViewport[4] = {};
        bool m_Active = false;
    };
}
