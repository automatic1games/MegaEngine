#include "OpenGLVertexArray.h"
#include "OpenGLDebugger.h"

static GLenum ShaderDataTypeToOpenGLBaseType(Mega::ShaderDataType type)
{
	switch (type)
	{
		case Mega::ShaderDataType::Float:    return GL_FLOAT;
		case Mega::ShaderDataType::Float2:   return GL_FLOAT;
		case Mega::ShaderDataType::Float3:   return GL_FLOAT;
		case Mega::ShaderDataType::Float4:   return GL_FLOAT;
		case Mega::ShaderDataType::Mat3:     return GL_FLOAT;
		case Mega::ShaderDataType::Mat4:     return GL_FLOAT;
		case Mega::ShaderDataType::Int:      return GL_INT;
		case Mega::ShaderDataType::Int2:     return GL_INT;
		case Mega::ShaderDataType::Int3:     return GL_INT;
		case Mega::ShaderDataType::Int4:     return GL_INT;
		case Mega::ShaderDataType::Bool:     return GL_BOOL;
	}
	ME_CORE_ERROR("Unknown ShaderDataType!");
	return 0;
}

Mega::OpenGL::OpenGLVertexArray::OpenGLVertexArray()
{
	glGenVertexArrays(1, &m_RendererID);
}

Mega::OpenGL::OpenGLVertexArray::~OpenGLVertexArray()
{
	glDeleteVertexArrays(1, &m_RendererID);
}

void Mega::OpenGL::OpenGLVertexArray::Bind() const
{
	glBindVertexArray(m_RendererID);
}

void Mega::OpenGL::OpenGLVertexArray::Unbind() const
{
	glBindVertexArray(0);
}

void Mega::OpenGL::OpenGLVertexArray::AddVertexBuffer(const Ref<VertexBuffer>& vertexBuffer)
{
	glBindVertexArray(m_RendererID);
	vertexBuffer->BindBuffer();

	const auto& layout = vertexBuffer->GetLayout();
	for(size_t i = 0; i < layout.GetElements().size(); i++)
	{
		const auto& element = layout.GetElements()[i];
		glEnableVertexAttribArray(i);
		glVertexAttribPointer(i, element.GetComponentCount(),
			ShaderDataTypeToOpenGLBaseType(element.Type), element.Normalized, layout.GetStride(),
			(const void*)element.Offset);
	}
	m_VertexBuffers.push_back(vertexBuffer);
}

void Mega::OpenGL::OpenGLVertexArray::SetIndexBuffer(const Ref<IndexBuffer>& indexBuffer)
{
	glBindVertexArray(m_RendererID);
	indexBuffer->Bind();
	m_IndexBuffer = indexBuffer;
}
