#include "OpenGLTexture.h"
#include "Core/Log.h"
#include "OpenGLDebugger.h"
#include "FileSystem/EnginePaths.h"

#include <glad/glad.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <filesystem>

Mega::OpenGLTexture::OpenGLTexture(const String& path)
{
	if (stbi_is_hdr(path.c_str()))
	{
		LoadHDRTexture(path);
		return;
	}

	glGenTextures(1, &m_TextureID);

	int width, height, nrChannels;
	unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
	ME_CORE_TRACE(path.c_str());

	if (data)
	{
		glBindTexture(GL_TEXTURE_2D, m_TextureID);

		GLenum format;
		if (nrChannels == 1)
			format = GL_RED;
		else if (nrChannels == 3)
			format = GL_RGB;
		else if (nrChannels == 4)
			format = GL_RGBA;

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		ME_CORE_INFO("Width: {0}, Height: {1}, Channels: {2}", width, height, nrChannels);
		ME_CORE_INFO("Data ptr: {0}", (void*)data);
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		ME_CORE_ERROR("STB reason: {0}", stbi_failure_reason());
		ME_CORE_ERROR("Failed to load texture!");
	}

	glBindTexture(GL_TEXTURE_2D, 0);
	stbi_image_free(data);
}

Mega::OpenGLTexture::OpenGLTexture(const std::vector<String>& faces)
{
	glGenTextures(1, &m_CubemapTextureID);
	glBindTexture(GL_TEXTURE_CUBE_MAP, m_CubemapTextureID);

	int width, height, nrChannels;

	for (size_t i = 0; i < faces.size(); i++)
	{
		unsigned char* data = stbi_load(EngineContent::GetRoot(faces[i]).string().c_str(), &width, &height, &nrChannels, 0);
		if (data)
		{
			GLenum format;
			if (nrChannels == 1)
				format = GL_RED;
			else if (nrChannels == 3)
				format = GL_RGB;
			else if (nrChannels == 4)
				format = GL_RGBA;

			ME_CORE_TRACE("Loaded cubemap face: {0}", faces[i]);
			ME_CORE_TRACE("Cubemap format: {0}", format);
			glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
			stbi_image_free(data);
		}
		else
		{
			ME_CORE_ERROR("STB reason: {0}", stbi_failure_reason());
			ME_CORE_ERROR("Cubemap texture failed to load! | {0}", faces[i]);
			stbi_image_free(data);
		}
	}

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
}

Mega::OpenGLTexture::OpenGLTexture(const CubemapSpecs& specs) : m_CubemapSize(specs.Size)
{
	if (specs.Size == 0)
	{
		throw std::invalid_argument("Cubemap size cannot be zero");
	}

	GLint previousBinding = 0;

	glGetIntegerv(GL_TEXTURE_BINDING_CUBE_MAP, &previousBinding);
	glGenTextures(1, &m_CubemapTextureID);
	glBindTexture(GL_TEXTURE_CUBE_MAP, m_CubemapTextureID);

	for (uint i = 0; i < 6; i++)
	{
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGBA16F, specs.Size, specs.Size, 0, GL_RGBA, GL_FLOAT, nullptr);
	}

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
	glBindTexture(GL_TEXTURE_CUBE_MAP, previousBinding);
}

Mega::OpenGLTexture::~OpenGLTexture()
{
	DeleteTexture();
}

void Mega::OpenGLTexture::BindTexture(uint slot)
{
	m_TextureSlot = slot;
	glActiveTexture(GL_TEXTURE0 + slot);
	glBindTexture(GL_TEXTURE_2D, m_TextureID);
}

void Mega::OpenGLTexture::BindCubemapTexture(uint slot)
{
	m_TextureSlot = slot;
	glActiveTexture(GL_TEXTURE0 + slot);
	glBindTexture(GL_TEXTURE_CUBE_MAP, m_CubemapTextureID);
}

void Mega::OpenGLTexture::UnbindTexture()
{
	GLint previousSlot = 0;
	glGetIntegerv(GL_ACTIVE_TEXTURE, &previousSlot);
	glActiveTexture(GL_TEXTURE0 + m_TextureSlot);
	glBindTexture(GL_TEXTURE_2D, 0);
	glActiveTexture(previousSlot);
}

void Mega::OpenGLTexture::UnbindCubemapTexture()
{
	GLint previousSlot = 0;
	glGetIntegerv(GL_ACTIVE_TEXTURE, &previousSlot);
	glActiveTexture(GL_TEXTURE0 + m_TextureSlot);
	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
	glActiveTexture(previousSlot);
}

void Mega::OpenGLTexture::DeleteTexture()
{
	if (m_TextureID != 0)
	{
		glDeleteTextures(1, &m_TextureID);
		m_TextureID = 0;
	}

	if (m_CubemapTextureID != 0)
	{
		glDeleteTextures(1, &m_CubemapTextureID);
		m_CubemapTextureID = 0;
	}

	m_CubemapSize = 0;
}

void Mega::OpenGLTexture::LoadHDRTexture(const String& path)
{
	int width = 0;
	int height = 0;
	int nrChannels = 0;

	float* data = stbi_loadf(path.c_str(), &width, &height, &nrChannels, 4);

	if (!data)
	{
		ME_CORE_ERROR("Failed to load HDR texture: {0}", path);
		ME_CORE_ERROR("STB reason: {0}", stbi_failure_reason());
		throw std::runtime_error("Failed to load HDR texture");
	}

	const size_t rowSize = static_cast<size_t>(width) * 4;
	for (int y = 0; y < height / 2; y++)
	{
		float* top = data + y * rowSize;
		float* bottom = data + (height - 1 - y) * rowSize;
		std::swap_ranges(top, top + rowSize, bottom);
	}
	GLint previousBinding = 0;

	glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousBinding);
	glGenTextures(1, &m_TextureID);
	glBindTexture(GL_TEXTURE_2D, m_TextureID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, width, height, 0, GL_RGBA, GL_FLOAT, data);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glBindTexture(GL_TEXTURE_2D, previousBinding);

	stbi_image_free(data);

	ME_CORE_INFO("Loaded HDR texture: {0} | {1}x{2}", path, width, height);
}

