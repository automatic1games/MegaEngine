#include "UniformBuffer.h"
#include "Rendering/Backends/OpenGL/OpenGLUniformBuffer.h"
#include "Rendering/RHI/RendererAPI.h"

Ref<Mega::UniformBuffer> Mega::UniformBuffer::Create()
{
	switch (RendererAPI::GetAPI())
	{
	case RendererAPI::API::None:    ME_CORE_ASSERT_LOG("RendererAPI::None is not supported"); return nullptr;
	case RendererAPI::API::OpenGL:  return CreateRef<Mega::OpenGL::OpenGLUniformBuffer>();
	default:
		ME_CORE_ASSERT_LOG("Unknown RendererAPI!");
		return nullptr;
	}
}