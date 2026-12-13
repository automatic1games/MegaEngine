#include "RenderStateScope.h"
#include "RHI/RendererAPI.h"
#include "Backends/OpenGL/OpenGLRenderStateScope.h"

std::unique_ptr<Mega::RenderStateScope> Mega::RenderStateScope::Create(const Mega::RenderStateSpecification& specification)
{
    switch (RendererAPI::GetAPI())
    {
    case RendererAPI::API::OpenGL: 
        return std::make_unique<OpenGLRenderStateScope>(specification);

    default: 
        throw std::runtime_error("Unsupported graphics API");
    }
}
