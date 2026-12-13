#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"

namespace Mega
{
    enum class DepthComparison 
    { 
        Less,
        LessEqual,
        Greater,
        GreaterEqual,
        Always
    };

    struct RenderStateSpecification
    {
        bool DepthTest = true, DepthWrite = true;
        DepthComparison DepthFunction = DepthComparison::Less;
        bool CullFace = true, Blend = false, Scissor = false, Stencil = false, ColorWrite = true;
    };

    MEGA_API class RenderStateScope
    {
    public:
        virtual ~RenderStateScope() = default;
        static std::unique_ptr<RenderStateScope> Create(const RenderStateSpecification& specification);
    };
}