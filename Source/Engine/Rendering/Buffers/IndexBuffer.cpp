#include "IndexBuffer.h"
#include "Rendering/RHI/RendererAPI.h"
#include "Rendering/Backends/OpenGL/OpenGLIndexBuffer.h"

Ref<Mega::IndexBuffer> Mega::IndexBuffer::Create(const uint* indices, uint count)
{
	switch (RendererAPI::GetAPI())
	{
		case RendererAPI::API::None:    ME_CORE_CRITICAL("API not specified!"); return nullptr;
		case RendererAPI::API::OpenGL:  return CreateRef<Mega::OpenGL::OpenGLIndexBuffer>(indices, count);
	}
}