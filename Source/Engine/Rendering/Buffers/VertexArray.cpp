#include "VertexArray.h"
#include "Rendering/Backends/OpenGL/OpenGLVertexArray.h"
#include "Rendering/RHI/RendererAPI.h"

Ref<Mega::VertexArray> Mega::VertexArray::Create()
{
	switch (RendererAPI::GetAPI())
	{
	case RendererAPI::API::None:    ME_CORE_ASSERT_LOG("RendererAPI::None is not supported"); return nullptr;
	case RendererAPI::API::OpenGL:  return CreateRef<Mega::OpenGL::OpenGLVertexArray>();
	default:
		ME_CORE_ASSERT_LOG("Unknown RendererAPI!");
		return nullptr;
	}
}
