#include "OpenGLVertexBuffer.h"
#include "OpenGLDebugger.h"
#include "Utils/Assert.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>

Mega::OpenGL::OpenGLVertexBuffer::OpenGLVertexBuffer(uint size)
{
	ME_ASSERT(sizeof(uint32_t) == sizeof(GLuint), "Assertion Failed: Size in bytes of uint32_t doesn't match the size of GLuint!");
	glGenBuffers(1, &m_RendererID);
	glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
	glBufferData(GL_ARRAY_BUFFER, size, nullptr, GL_STATIC_DRAW);
	glCheckError();
}

Mega::OpenGL::OpenGLVertexBuffer::OpenGLVertexBuffer(const void* data, uint size)
{
	ME_ASSERT(sizeof(uint32_t) == sizeof(GLuint), "Assertion Failed: Size in bytes of uint32_t doesn't match the size of GLuint!");
	while (glGetError() != GL_NO_ERROR);
	glGenBuffers(1, &m_RendererID);
	glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
	glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
	glCheckError();
}

Mega::OpenGL::OpenGLVertexBuffer::~OpenGLVertexBuffer()
{
	if (m_RendererID != -1)
	{
		glDeleteBuffers(1, &m_RendererID);
		glCheckError();
	}
}

void Mega::OpenGL::OpenGLVertexBuffer::BindBuffer() const
{
	glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
	glCheckError();
}

void Mega::OpenGL::OpenGLVertexBuffer::UnbindBuffer() const
{
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glCheckError();
}

void Mega::OpenGL::OpenGLVertexBuffer::SetBufferData(const void* data, uint size)
{
	glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
	glBufferSubData(GL_ARRAY_BUFFER, 0, size, data);
	glCheckError();
}
