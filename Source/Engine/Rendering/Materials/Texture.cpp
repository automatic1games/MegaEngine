#include "Texture.h"
#include "Rendering/Backends/OpenGL/OpenGLTexture.h"
#include "FileSystem/EnginePaths.h"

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

void Mega::Texture::SetTexturePath(const String& path)
{
	m_TexturePath = path;
}
