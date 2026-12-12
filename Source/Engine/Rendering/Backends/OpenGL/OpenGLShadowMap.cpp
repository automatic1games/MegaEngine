#include "OpenGLShadowMap.h"
#include "Core/Log.h"
#include "OpenGLDebugger.h"

#include <glad/glad.h>

Mega::OpenGL::OpenGLShadowMap::OpenGLShadowMap(uint resolution)
{
	ME_CORE_TRACE("Depth Map Resolution:{0}", m_DepthMapResolution);
	Invalidate();
}

Mega::OpenGL::OpenGLShadowMap::~OpenGLShadowMap()
{
	glDeleteFramebuffers(1, &m_LightFBO);
	glDeleteTextures(1, &m_LightDepthMaps);
}

void Mega::OpenGL::OpenGLShadowMap::BindShadowMap()
{
	if (m_ShadowPassBound)
		return;

	glGetIntegerv(GL_CLIP_ORIGIN, &m_PreviousClipOrigin);
	glGetIntegerv(GL_CLIP_DEPTH_MODE, &m_PreviousClipDepthMode);
	glGetIntegerv(GL_DEPTH_FUNC, &m_PreviousDepthFunc);
	glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &m_PreviousDrawFBO);
	glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &m_PreviousReadFBO);
	glGetIntegerv(GL_VIEWPORT, m_PreviousViewport);
	glGetDoublev(GL_DEPTH_CLEAR_VALUE, &m_PreviousClearDepth);
	glGetDoublev(GL_DEPTH_RANGE, m_PreviousDepthRange);
	glGetBooleanv(GL_DEPTH_WRITEMASK, &m_PreviousDepthMask);
	m_PreviousDepthTest = glIsEnabled(GL_DEPTH_TEST) == GL_TRUE;
	m_PreviousScissorTest = glIsEnabled(GL_SCISSOR_TEST) == GL_TRUE;
	m_ShadowPassBound = true;

	glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_GREATER);
	glDepthMask(GL_TRUE);
	glClearDepth(0.0);
	glDepthRange(0.0, 1.0);
	glDisable(GL_SCISSOR_TEST);
	glBindFramebuffer(GL_FRAMEBUFFER, m_LightFBO);
	glViewport(0, 0, m_DepthMapResolution, m_DepthMapResolution);
	glClear(GL_DEPTH_BUFFER_BIT);
}

void Mega::OpenGL::OpenGLShadowMap::UnbindShadowMap()
{
	if (!m_ShadowPassBound)
		return;

	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, static_cast<GLuint>(m_PreviousDrawFBO));
	glBindFramebuffer(GL_READ_FRAMEBUFFER, static_cast<GLuint>(m_PreviousReadFBO));
	glViewport(m_PreviousViewport[0], m_PreviousViewport[1], m_PreviousViewport[2], m_PreviousViewport[3]);
	glClipControl(static_cast<GLenum>(m_PreviousClipOrigin), static_cast<GLenum>(m_PreviousClipDepthMode));
	glDepthFunc(static_cast<GLenum>(m_PreviousDepthFunc));
	glDepthMask(m_PreviousDepthMask);
	glClearDepth(m_PreviousClearDepth);
	glDepthRange(m_PreviousDepthRange[0], m_PreviousDepthRange[1]);
	if (m_PreviousDepthTest) glEnable(GL_DEPTH_TEST); else glDisable(GL_DEPTH_TEST);
	if (m_PreviousScissorTest) glEnable(GL_SCISSOR_TEST); else glDisable(GL_SCISSOR_TEST);
	m_ShadowPassBound = false;
}

void Mega::OpenGL::OpenGLShadowMap::ResizeFramebuffer(uint resolution)
{
	resolution = std::max(resolution, 1u);
	if (resolution == m_DepthMapResolution)
		return;
	m_DepthMapResolution = resolution;
	Invalidate();
}

uint Mega::OpenGL::OpenGLShadowMap::GetDepthTexture() const
{
	return m_LightDepthMaps;
}
void Mega::OpenGL::OpenGLShadowMap::Invalidate()
{
	if (m_LightFBO)
	{
		glDeleteFramebuffers(1, &m_LightFBO);
		glDeleteTextures(1, &m_LightDepthMaps);
	}
	glGenFramebuffers(1, &m_LightFBO);

	glGenTextures(1, &m_LightDepthMaps);
	glBindTexture(GL_TEXTURE_2D_ARRAY, m_LightDepthMaps);
	glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_DEPTH_COMPONENT32F, m_DepthMapResolution, m_DepthMapResolution, CascadeCount, 0,
		GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_COMPARE_FUNC, GL_GEQUAL);
	constexpr float borderColor[] = { 0.0, 0.0, 0.0, 0.0 };
	glTexParameterfv(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_BORDER_COLOR, borderColor);

	glBindFramebuffer(GL_FRAMEBUFFER, m_LightFBO);
	glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, m_LightDepthMaps, 0);
	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
		ME_CORE_ERROR("Shadow map framebuffer is not complete!");

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
