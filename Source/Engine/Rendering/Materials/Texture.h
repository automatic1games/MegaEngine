#pragma once

#include "Core/Core.h"
#include "Core/CoreMinimal.h"

namespace Mega {

	enum class TextureFormat
	{
		R8,
		R16,
		RG8,
		RG16,
		RGB8,
		RGB16,
		RGBA8,
		RGBA16,
		RGB16F,
		RGB5_A1,
		RGB10_A2,
		RGBA16F,
		RGBA32F,
		R11F_G11F_B10F,
		SRGB8,
		SRGB8_ALPHA8
	};

	struct CubemapSpecs
	{
		uint Size = 512;
		TextureFormat Format = TextureFormat::RGBA16F;
	};

	class MEGA_API Texture : public RefCounted
	{
	public:
		virtual ~Texture() = default;

		static Ref<Texture> Create(const String& path);
		static Ref<Texture> CreateCubemap(const std::vector<String>& faces);
		static Ref<Texture> CreateCubemap(const CubemapSpecs& specs);
		virtual void BindTexture(uint slot) = 0;
		virtual void BindCubemapTexture(uint slot) = 0;
		virtual void UnbindTexture() = 0;
		virtual void UnbindCubemapTexture() = 0;
		virtual void DeleteTexture() = 0;

		virtual uint GetTextureID() const = 0;
		virtual uint GetTextureSlot() const = 0;

		inline const String& GetTexturePath() const { return m_TexturePath; }
		void SetTexturePath(const String& path);

	private:
		String m_TexturePath;
	};
}