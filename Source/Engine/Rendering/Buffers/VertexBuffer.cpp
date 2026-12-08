#include "VertexBuffer.h"
#include "Rendering/RHI/RendererAPI.h"
#include "Rendering/Backends/OpenGL/OpenGLVertexBuffer.h"

Ref<Mega::VertexBuffer> Mega::VertexBuffer::Create(uint size)
{
	switch (RendererAPI::GetAPI())
	{
		case RendererAPI::API::None:    ME_CORE_CRITICAL("API not specified!"); return nullptr;
		case RendererAPI::API::OpenGL:  return CreateRef<Mega::OpenGL::OpenGLVertexBuffer>(size);
	}
}

Ref<Mega::VertexBuffer> Mega::VertexBuffer::Create(const void* vertices, uint size)
{
	switch (RendererAPI::GetAPI())
	{
		case RendererAPI::API::None:    ME_CORE_CRITICAL("API not specified!"); return nullptr;
		case RendererAPI::API::OpenGL:  return CreateRef<Mega::OpenGL::OpenGLVertexBuffer>(vertices, size);
	}
}
