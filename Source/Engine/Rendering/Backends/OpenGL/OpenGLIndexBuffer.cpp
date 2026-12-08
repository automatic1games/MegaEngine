#include "OpenGLIndexBuffer.h"
#include "OpenGLDebugger.h"
#include "Utils/Assert.h"

#include <glad/glad.h>

Mega::OpenGL::OpenGLIndexBuffer::OpenGLIndexBuffer(const uint* indices, uint count) : m_Count(count)
{
	ME_ASSERT(sizeof(uint32_t) == sizeof(GLuint), "Assertion Failed: Size in bytes of uint32_t doesn't match the size of GLuint!");
	glGenBuffers(1, &m_RendererID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(uint32_t), indices, GL_STATIC_DRAW);
	glCheckError();
}

Mega::OpenGL::OpenGLIndexBuffer::~OpenGLIndexBuffer()
{
	glDeleteBuffers(1, &m_RendererID);
	glCheckError();
}

void Mega::OpenGL::OpenGLIndexBuffer::Bind()
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID);
	glCheckError();
}

void Mega::OpenGL::OpenGLIndexBuffer::Unbind()
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	glCheckError();
}
