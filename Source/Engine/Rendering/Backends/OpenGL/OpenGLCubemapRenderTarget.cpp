#include "OpenGLCubemapRenderTarget.h"
#include "OpenGLTexture.h"
#include <glad/glad.h>

Mega::OpenGLCubemapRenderTarget::OpenGLCubemapRenderTarget(uint32_t resolution) : m_Resolution(resolution)
{
    GLint maxSize = 0;
    GLint previous = 0;
    glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE, &maxSize);

    if (!resolution || resolution > static_cast<uint32_t>(maxSize))
        throw std::invalid_argument("Invalid capture resolution");

    glGetIntegerv(GL_RENDERBUFFER_BINDING, &previous);
    glGenFramebuffers(1, &m_Framebuffer);
    glGenRenderbuffers(1, &m_DepthBuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, m_DepthBuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, resolution, resolution);
    glBindRenderbuffer(GL_RENDERBUFFER, previous);
}
Mega::OpenGLCubemapRenderTarget::~OpenGLCubemapRenderTarget()
{
    End();
    glDeleteFramebuffers(1, &m_Framebuffer);
    glDeleteRenderbuffers(1, &m_DepthBuffer);
}
void Mega::OpenGLCubemapRenderTarget::Begin()
{
    if (m_Active) throw std::logic_error("Capture already active");

    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &m_PreviousFramebuffer);
    glGetIntegerv(GL_VIEWPORT, m_PreviousViewport);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, m_Framebuffer);
    glFramebufferRenderbuffer(GL_DRAW_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_DepthBuffer);
    glDrawBuffer(GL_COLOR_ATTACHMENT0);
    glViewport(0, 0, m_Resolution, m_Resolution);
    m_Active = true;
}
void Mega::OpenGLCubemapRenderTarget::BindFace(const Texture& cubemap, CubemapFace face, uint32_t mipLevel)
{
    if (!m_Active) throw std::logic_error("Capture is not active");

    const auto* texture = dynamic_cast<const OpenGLTexture*>(&cubemap);
    if (!texture || !texture->GetCubemapTextureID()) 
        throw std::invalid_argument("Invalid OpenGL cubemap");

    const auto index = static_cast<uint32_t>(face);
    if (index >= 6 || mipLevel != 0 || texture->GetCubemapSize() != m_Resolution)
        throw std::invalid_argument("Invalid cubemap face, resolution or mip level");

    glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_CUBE_MAP_POSITIVE_X + index, texture->GetCubemapTextureID(), mipLevel);

    if (glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        throw std::runtime_error("Cubemap framebuffer incomplete");
}
void Mega::OpenGLCubemapRenderTarget::Clear()
{
    if (!m_Active) 
        throw std::logic_error("Capture is not active");

    const float color[] = { 0,0,0,1 };
    const float depth = 1.0f;
    glClearBufferfv(GL_COLOR, 0, color);
    glClearBufferfv(GL_DEPTH, 0, &depth);
}
void Mega::OpenGLCubemapRenderTarget::End() noexcept
{
    if (!m_Active) return;

    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, m_PreviousFramebuffer);
    glViewport(m_PreviousViewport[0], m_PreviousViewport[1], m_PreviousViewport[2], m_PreviousViewport[3]);
    m_Active = false;
}
