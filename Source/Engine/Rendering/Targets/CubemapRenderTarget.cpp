#include "CubemapRenderTarget.h"
#include "Rendering/RHI/RendererAPI.h"
#include "Rendering/Backends/OpenGL/OpenGLCubemapRenderTarget.h"

std::unique_ptr<Mega::CubemapRenderTarget> Mega::CubemapRenderTarget::Create(uint32_t resolution)
{
    switch (RendererAPI::GetAPI())
    {
    case RendererAPI::API::OpenGL: return std::make_unique<OpenGLCubemapRenderTarget>(resolution);
    default: 
        throw std::runtime_error("Unsupported graphics API");
    }
}
