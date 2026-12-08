#pragma once

#include "Rendering/Buffers/UniformBuffer.h"

namespace Mega::OpenGL {
	class MEGA_API OpenGLUniformBuffer : public UniformBuffer
	{
	public:
		OpenGLUniformBuffer();
		~OpenGLUniformBuffer();

		virtual void BindUniformBuffer() override;
		virtual void UnbindUniformBuffer() override;

	private:
		uint m_UBO;
	};
}