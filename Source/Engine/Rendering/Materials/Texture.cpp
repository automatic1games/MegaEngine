#include "Texture.h"
#include "Rendering/Backends/OpenGL/OpenGLTexture.h"
#include "FileSystem/EnginePaths.h"
#include "Rendering/RHI/RendererAPI.h"

Ref<Mega::Texture> Mega::Texture::Create(const String& path)
{
	Ref<Texture> texture = CreateRef<OpenGLTexture>(EngineContent::GetRoot(path).string());
	texture->SetTexturePath(path);
	return texture;
}

Ref<Mega::Texture> Mega::Texture::CreateCubemap(const std::vector<String>& faces)
{
	return CreateRef<OpenGLTexture>(faces);
}

Ref<Mega::Texture> Mega::Texture::CreateCubemap(const Mega::CubemapSpecs& specs)
{
	switch (RendererAPI::GetAPI())
	{
	case RendererAPI::API::None:    ME_CORE_ASSERT_LOG("RendererAPI::None is not supported"); return nullptr;
	case RendererAPI::API::OpenGL:	return CreateRef<OpenGLTexture>(specs);
	default:
		ME_CORE_ASSERT_LOG("Unknown RendererAPI!");
		return nullptr;
	}
}

void Mega::Texture::SetTexturePath(const String& path)
{
	m_TexturePath = path;
}
