#pragma once

#include "Rendering/Materials/Texture.h"

namespace Mega {

	class MEGA_API OpenGLTexture : public Texture
	{
    public:
        OpenGLTexture(const String& path);
        OpenGLTexture(const std::vector<String>& faces);
        OpenGLTexture(const CubemapSpecs& specs);

        ~OpenGLTexture() override;

        OpenGLTexture(const OpenGLTexture&) = delete;
        OpenGLTexture& operator=(const OpenGLTexture&) = delete;

        virtual void BindTexture(uint slot) override;
        virtual void BindCubemapTexture(uint slot) override;

        virtual void UnbindTexture() override;
        virtual void UnbindCubemapTexture() override;

        virtual void DeleteTexture() override;

        virtual uint GetTextureID() const override
        {
            return m_TextureID;
        }

        virtual uint GetTextureSlot() const override
        {
            return m_TextureSlot;
        }

        uint GetCubemapTextureID() const
        {
            return m_CubemapTextureID;
        }

        uint GetCubemapSize() const
        {
            return m_CubemapSize;
        }

    private:
        void LoadHDRTexture(const String& path);

    private:
        uint m_TextureID = 0;
        uint m_CubemapTextureID = 0;
        uint m_TextureSlot = 0;

        uint m_CubemapSize = 0;
	};
}