#pragma once

#include "Rendering/RHI/RendererAPI.h"

#include <glad/glad.h>

namespace Mega::OpenGL {

	class MEGA_API OpenGLAPI : public RendererAPI
	{
	public:
		OpenGLAPI();
		~OpenGLAPI();

		virtual void Init() override;
		virtual void ClearColor(const Vector4& color) override;
		virtual void Clear(APIEnum target) override;
		virtual void SetViewport(uint x, uint y, uint width, uint height) override;
		virtual void DrawIndexed(const Ref<VertexArray>& vao, uint indexCount = 0) override;
		virtual void SetDepthFunc(APIEnum func) override;
		virtual void ClearDepth(float value) override;
		virtual void BindTexture(uint slot, uint textureID) override;
		virtual void BindTextureArray(uint slot, uint textureID) override;
		virtual void BindFramebuffer(APIEnum target, uint framebuffer) override;
		virtual void UnbindFramebuffer(APIEnum target) override;
		virtual void BufferSubData(APIEnum target, uint offset, size_t size, const void* data) override;
		virtual void CullFace(APIEnum target) override;
		virtual void Enable(APIEnum target) override;
		virtual void Disable(APIEnum target) override;
		virtual void BlitFramebuffer(uint srcX0, uint srcY0, uint srcX1, uint srcY1, uint dstX0, uint dstY0, uint dstX1, uint dstY1,
			APIEnum mask, APIEnum filter) override;
		virtual void ReadBuffer(APIEnum target) override;
		virtual void DrawBuffer(APIEnum target) override;

	private:
		static GLenum ToGLEnum(APIEnum value);
	};
}