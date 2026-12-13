#pragma once

#include "Rendering/Materials/Texture.h"

namespace Mega
{
    enum class CubemapFace : uint32_t 
    { 
        PositiveX, 
        NegativeX, 
        PositiveY, 
        NegativeY, 
        PositiveZ, 
        NegativeZ 
    };

    class MEGA_API CubemapRenderTarget
    {
    public:
        virtual ~CubemapRenderTarget() = default;
        virtual void Begin() = 0;
        virtual void End() noexcept = 0;
        virtual void BindFace(const Texture& cubemap, CubemapFace face, uint32_t mipLevel = 0) = 0;
        virtual void Clear() = 0;
        static std::unique_ptr<CubemapRenderTarget> Create(uint32_t resolution);
    };
}