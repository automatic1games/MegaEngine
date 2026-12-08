#include "Mesh.h"
#include "Utils/DebugTools.h"

Mega::Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<uint>& indices)
{
	if (!vertices.empty())
	{
		m_HasBounds = true;
		m_BoundsMin = vertices.front().Position;
		m_BoundsMax = vertices.front().Position;

		for (const Vertex& vertex : vertices)
		{
			const Vector3& p = vertex.Position;
			m_BoundsMin.x = std::min(m_BoundsMin.x, p.x);
			m_BoundsMin.y = std::min(m_BoundsMin.y, p.y);
			m_BoundsMin.z = std::min(m_BoundsMin.z, p.z);
			m_BoundsMax.x = std::max(m_BoundsMax.x, p.x);
			m_BoundsMax.y = std::max(m_BoundsMax.y, p.y);
			m_BoundsMax.z = std::max(m_BoundsMax.z, p.z);
		}
	}

	m_VAO = VertexArray::Create();
	m_VAO->Bind();
	m_VBO = VertexBuffer::Create(vertices.data(), vertices.size() * sizeof(Vertex));
	Console::AddVertices(vertices.size());
	m_VBO->SetLayout({
		{ ShaderDataType::Float3, "aPos" },
		{ ShaderDataType::Float3, "aNormal" },
		{ ShaderDataType::Float2, "aTexCoords" },
		{ ShaderDataType::Float3, "aTangent" },
		{ ShaderDataType::Float3, "aBitangent" },
		{ ShaderDataType::Int4, "aBoneIDs" },
		{ ShaderDataType::Float4, "aWeights" }
		});

	m_IBO = IndexBuffer::Create(indices.data(), indices.size());
	Console::AddIndices(indices.size());
	m_VAO->AddVertexBuffer(m_VBO);
	m_VAO->SetIndexBuffer(m_IBO);
	m_VAO->Unbind();
}
