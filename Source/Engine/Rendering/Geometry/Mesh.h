#pragma once

#include "Rendering/Buffers/VertexArray.h"
#include "Rendering/Buffers/VertexBuffer.h"
#include "Rendering/Buffers/IndexBuffer.h"
#include "Rendering/Buffers/Vertex.h"

namespace Mega {

	class MEGA_API Mesh : public RefCounted
	{
	public:
		Mesh(const std::vector<Vertex>& vertices, const std::vector<uint>& indices);
		const Ref<VertexArray>& GetVertexArray() const { return m_VAO; }

		bool HasBounds() const { return m_HasBounds; }
		const Vector3& GetBoundsMin() const { return m_BoundsMin; }
		const Vector3& GetBoundsMax() const { return m_BoundsMax; }
		Vector3 GetBoundsSize() const { return m_BoundsMax - m_BoundsMin; }
		Vector3 GetBoundsCenter() const { return (m_BoundsMin + m_BoundsMax) * 0.5f; }

	private:
		Vector3 m_BoundsMin{ 0.0f, 0.0f, 0.0f };
		Vector3 m_BoundsMax{ 0.0f, 0.0f, 0.0f };
		bool m_HasBounds = false;
		Ref<VertexArray> m_VAO;
		Ref<VertexBuffer> m_VBO;
		Ref<IndexBuffer> m_IBO;
	};
}

