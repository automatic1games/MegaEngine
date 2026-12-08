#include "Framebuffer.h"
#include "Rendering/Backends/OpenGL/OpenGLFramebuffer.h"
#include "Rendering/RHI/RendererAPI.h"

Ref<Mega::Framebuffer> Mega::Framebuffer::Create(const FramebufferSpecification& specs)
{
	switch (RendererAPI::GetAPI())
	{
	case RendererAPI::API::None:    ME_CORE_ASSERT_LOG("RendererAPI::None is not supported"); return nullptr;
	case RendererAPI::API::OpenGL:  return CreateRef<Mega::OpenGL::OpenGLFramebuffer>(specs);
	default:
		ME_CORE_ASSERT_LOG("Unknown RendererAPI!");
		return nullptr;
	}
}