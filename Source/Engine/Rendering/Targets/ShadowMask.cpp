#include "ShadowMask.h"
#include "Rendering/RHI/RendererAPI.h"
#include "Rendering/Backends/OpenGL/OpenGLShadowMask.h"

Ref<Mega::ShadowMask> Mega::ShadowMask::Create()
{
	switch (RendererAPI::GetAPI())
	{
	case RendererAPI::API::None:    ME_CORE_ASSERT_LOG("RendererAPI::None is not supported"); return nullptr;
	case RendererAPI::API::OpenGL:  return CreateRef<Mega::OpenGL::OpenGLShadowMask>();
	default:
		ME_CORE_ASSERT_LOG("Unknown RendererAPI!");
		return nullptr;
	}
}
