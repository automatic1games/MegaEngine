#pragma once

#include "Rendering/Targets/ShadowMap.h"

namespace Mega::OpenGL {
	class MEGA_API OpenGLShadowMap : public ShadowMap
	{
	public:
		OpenGLShadowMap(uint resolution);
		~OpenGLShadowMap();

		virtual void BindShadowMap() override;
		virtual void UnbindShadowMap() override;
		virtual void ResizeFramebuffer(uint resolution) override;
		virtual uint GetDepthTexture() const override;

	private:
		void Invalidate();

		int m_PreviousClipOrigin = 0;
		int m_PreviousClipDepthMode = 0;
		int m_PreviousDepthFunc = 0;
		int m_PreviousDrawFBO = 0;
		int m_PreviousReadFBO = 0;
		int m_PreviousViewport[4]{};
		double m_PreviousClearDepth = 1.0;
		double m_PreviousDepthRange[2]{ 0.0, 1.0 };
		unsigned char m_PreviousDepthMask = 1;
		bool m_PreviousDepthTest = false;
		bool m_PreviousScissorTest = false;
		bool m_ShadowPassBound = false;
	};
}