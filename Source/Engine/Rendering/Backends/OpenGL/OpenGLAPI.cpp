#include "OpenGLAPI.h"
#include "OpenGLDebugger.h"
#include "Utils/DebugTools.h"
#include "Utils/Assert.h"

Mega::OpenGL::OpenGLAPI::OpenGLAPI()
{
	ME_CORE_INFO("OpenGL version: {0}", (const char*)glGetString(GL_VERSION));

	const GLubyte* renderer = glGetString(GL_RENDERER);
	if (renderer) {
		ME_CORE_INFO("Device: {0}", (const char*)renderer);
	}
}

Mega::OpenGL::OpenGLAPI::~OpenGLAPI()
{
	
}

void Mega::OpenGL::OpenGLAPI::Init()
{
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glFrontFace(GL_CW);
	glDepthFunc(GL_GREATER);
	glClearDepth(0.0f);
	glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Mega::OpenGL::OpenGLAPI::ClearColor(const Vector4& color)
{
	glClearColor(color.r, color.g, color.b, color.a);
}

void Mega::OpenGL::OpenGLAPI::Clear(APIEnum func)
{
	glClear(ToGLEnum(func));
}

void Mega::OpenGL::OpenGLAPI::SetViewport(uint x, uint y, uint width, uint height)
{
	glViewport(x, y, width, height);
}

void Mega::OpenGL::OpenGLAPI::DrawIndexed(const Ref<VertexArray>& vao, uint indexCount)
{
	vao->Bind();
	uint count = indexCount ? indexCount : vao->GetIndexBuffer()->GetCount();
	glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, nullptr);
	ME_COUNT_DRAW_CALL;
}

void Mega::OpenGL::OpenGLAPI::SetDepthFunc(APIEnum func)
{
	glDepthFunc(ToGLEnum(func));
}

void Mega::OpenGL::OpenGLAPI::ClearDepth(float value)
{
	glClearDepth(value);
}

void Mega::OpenGL::OpenGLAPI::BindTexture(uint slot, uint textureID)
{
	glActiveTexture(GL_TEXTURE0 + slot);
	glBindTexture(GL_TEXTURE_2D, textureID);
}

void Mega::OpenGL::OpenGLAPI::BindTextureArray(uint slot, uint textureID)
{
	glActiveTexture(GL_TEXTURE0 + slot);
	glBindTexture(GL_TEXTURE_2D_ARRAY, textureID);
}

void Mega::OpenGL::OpenGLAPI::BindFramebuffer(APIEnum target, uint framebuffer)
{
	glBindFramebuffer(ToGLEnum(target), framebuffer);
}

void Mega::OpenGL::OpenGLAPI::UnbindFramebuffer(APIEnum target)
{
	glBindFramebuffer(ToGLEnum(target), 0);
}

void Mega::OpenGL::OpenGLAPI::BufferSubData(APIEnum target, uint offset, size_t size, const void* data)
{
	glBufferSubData(ToGLEnum(target), offset, size, data);
}

void Mega::OpenGL::OpenGLAPI::CullFace(APIEnum target)
{
	glCullFace(ToGLEnum(target));
}

void Mega::OpenGL::OpenGLAPI::Enable(APIEnum target)
{
	glEnable(ToGLEnum(target));
}

void Mega::OpenGL::OpenGLAPI::Disable(APIEnum target)
{
	glDisable(ToGLEnum(target));
}

void Mega::OpenGL::OpenGLAPI::BlitFramebuffer(uint srcX0, uint srcY0, uint srcX1, uint srcY1, uint dstX0, uint dstY0, uint dstX1, uint dstY1,
	APIEnum mask, APIEnum filter)
{
	glBlitFramebuffer(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, ToGLEnum(mask), ToGLEnum(filter));
}

void Mega::OpenGL::OpenGLAPI::ReadBuffer(APIEnum target)
{
	glReadBuffer(ToGLEnum(target));
}

void Mega::OpenGL::OpenGLAPI::DrawBuffer(APIEnum target)
{
	glDrawBuffer(ToGLEnum(target));
}

GLenum Mega::OpenGL::OpenGLAPI::ToGLEnum(APIEnum value)
{
	switch (value)
	{
		// Masks
		case APIEnum::API_DEPTH_BUFFER_BIT:   return GL_DEPTH_BUFFER_BIT;
		case APIEnum::API_STENCIL_BUFFER_BIT: return GL_STENCIL_BUFFER_BIT;
		case APIEnum::API_COLOR_BUFFER_BIT:   return GL_COLOR_BUFFER_BIT;

		// Booleans
		case APIEnum::API_FALSE: return GL_FALSE;
		case APIEnum::API_TRUE:  return GL_TRUE;

		// Primitive types
		case APIEnum::API_POINTS:         return GL_POINTS;
		case APIEnum::API_LINES:          return GL_LINES;
		case APIEnum::API_LINE_LOOP:      return GL_LINE_LOOP;
		case APIEnum::API_LINE_STRIP:     return GL_LINE_STRIP;
		case APIEnum::API_TRIANGLES:      return GL_TRIANGLES;
		case APIEnum::API_TRIANGLE_STRIP: return GL_TRIANGLE_STRIP;
		case APIEnum::API_TRIANGLE_FAN:   return GL_TRIANGLE_FAN;
		case APIEnum::API_QUADS:          return GL_QUADS;

		// Depth/stencil comparison functions
		case APIEnum::API_NEVER:    return GL_NEVER;
		case APIEnum::API_LESS:     return GL_LESS;
		case APIEnum::API_EQUAL:    return GL_EQUAL;
		case APIEnum::API_LEQUAL:   return GL_LEQUAL;
		case APIEnum::API_GREATER:  return GL_GREATER;
		case APIEnum::API_NOTEQUAL: return GL_NOTEQUAL;
		case APIEnum::API_GEQUAL:   return GL_GEQUAL;
		case APIEnum::API_ALWAYS:   return GL_ALWAYS;
		case APIEnum::API_NEAREST:   return GL_NEAREST;

		// Blend factors
		case APIEnum::API_ZERO:                return GL_ZERO;
		case APIEnum::API_ONE:                 return GL_ONE;
		case APIEnum::API_SRC_COLOR:           return GL_SRC_COLOR;
		case APIEnum::API_ONE_MINUS_SRC_COLOR:  return GL_ONE_MINUS_SRC_COLOR;
		case APIEnum::API_SRC_ALPHA:            return GL_SRC_ALPHA;
		case APIEnum::API_ONE_MINUS_SRC_ALPHA:  return GL_ONE_MINUS_SRC_ALPHA;
		case APIEnum::API_DST_ALPHA:            return GL_DST_ALPHA;
		case APIEnum::API_ONE_MINUS_DST_ALPHA:  return GL_ONE_MINUS_DST_ALPHA;
		case APIEnum::API_DST_COLOR:            return GL_DST_COLOR;
		case APIEnum::API_ONE_MINUS_DST_COLOR:  return GL_ONE_MINUS_DST_COLOR;
		case APIEnum::API_SRC_ALPHA_SATURATE:   return GL_SRC_ALPHA_SATURATE;
		case APIEnum::API_FRAMEBUFFER:   return GL_FRAMEBUFFER;
		case APIEnum::API_UNIFORM_BUFFER:   return GL_UNIFORM_BUFFER;
		case APIEnum::API_BACK:   return GL_BACK;
		case APIEnum::API_FRONT:   return GL_FRONT;

		case APIEnum::API_BLEND: return GL_BLEND;
		case APIEnum::API_DEPTH_TEST: return GL_DEPTH_TEST;
		case APIEnum::API_CULL_FACE: return GL_CULL_FACE;
		case APIEnum::API_DITHER: return GL_DITHER;
		case APIEnum::API_MULTISAMPLE: return GL_MULTISAMPLE;
		case APIEnum::API_STENCIL_TEST: return GL_STENCIL_TEST;
		case APIEnum::API_SCISSOR_TEST: return GL_SCISSOR_TEST;

		case APIEnum::API_READ_FRAMEBUFFER: return GL_READ_FRAMEBUFFER;
		case APIEnum::API_DRAW_FRAMEBUFFER: return GL_DRAW_FRAMEBUFFER;
		case APIEnum::API_COLOR_ATTACHMENT0: return GL_COLOR_ATTACHMENT0;
	}

	ME_ASSERT(false, "Assertion Failed: Unsupported APIEnum value in OpenGLAPI::ToGLEnum");
	return 0;
}
