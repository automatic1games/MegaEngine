#include "RendererAPI.h"
#include "Rendering/Backends/OpenGL/OpenGLAPI.h"
#include "Utils/Assert.h"

Mega::RendererAPI::API Mega::RendererAPI::s_API = RendererAPI::API::OpenGL;

Scope<Mega::RendererAPI> Mega::RendererAPI::Create()
{
	switch (s_API)
	{
		case API::None:    ME_CORE_ASSERT_LOG("RendererAPI::None is not supported"); return nullptr;
		case API::OpenGL:  return CreateScope<Mega::OpenGL::OpenGLAPI>();
		default:
			ME_CORE_ASSERT_LOG("Unknown RendererAPI!");
			return nullptr;
	}
}
