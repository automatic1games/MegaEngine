#pragma once

#include "Rendering/RenderStateScope.h"
#include <glad/glad.h>

namespace Mega
{
    class MEGA_API OpenGLRenderStateScope final : public RenderStateScope
    {
    public:
        explicit OpenGLRenderStateScope(const RenderStateSpecification& s)
        {
            m_DepthTest = glIsEnabled(GL_DEPTH_TEST);
            m_CullFace = glIsEnabled(GL_CULL_FACE);
            m_Blend = glIsEnabledi(GL_BLEND, 0);
            m_Scissor = glIsEnabled(GL_SCISSOR_TEST);
            m_Stencil = glIsEnabled(GL_STENCIL_TEST);
            glGetBooleanv(GL_DEPTH_WRITEMASK, &m_DepthWrite);
            glGetIntegerv(GL_DEPTH_FUNC, &m_DepthFunction);
            glGetBooleani_v(GL_COLOR_WRITEMASK, 0, m_ColorWrite);
            Set(GL_DEPTH_TEST, s.DepthTest); Set(GL_CULL_FACE, s.CullFace);
            Set(GL_SCISSOR_TEST, s.Scissor); Set(GL_STENCIL_TEST, s.Stencil);
            SetBlend(s.Blend);
            glDepthMask(s.DepthWrite ? GL_TRUE : GL_FALSE);
            glDepthFunc(Convert(s.DepthFunction));
            glColorMaski(0, s.ColorWrite, s.ColorWrite, s.ColorWrite, s.ColorWrite);
        }

        ~OpenGLRenderStateScope() override
        {
            Set(GL_DEPTH_TEST, m_DepthTest); Set(GL_CULL_FACE, m_CullFace);
            Set(GL_SCISSOR_TEST, m_Scissor); Set(GL_STENCIL_TEST, m_Stencil);
            SetBlend(m_Blend);
            glDepthMask(m_DepthWrite); glDepthFunc(m_DepthFunction);
            glColorMaski(0, m_ColorWrite[0], m_ColorWrite[1], m_ColorWrite[2], m_ColorWrite[3]);
        }

        OpenGLRenderStateScope(const OpenGLRenderStateScope&) = delete;
        OpenGLRenderStateScope& operator=(const OpenGLRenderStateScope&) = delete;

    private:
        static void Set(GLenum cap, bool enabled) { if (enabled) glEnable(cap); else glDisable(cap); }
        static void SetBlend(bool enabled) { if (enabled) glEnablei(GL_BLEND, 0); else glDisablei(GL_BLEND, 0); }

        static GLenum Convert(DepthComparison d)
        {
            switch (d) { case DepthComparison::LessEqual: return GL_LEQUAL; case DepthComparison::Always: return GL_ALWAYS; default: return GL_LESS; }
        }

        GLboolean m_DepthTest, m_CullFace, m_Blend, m_Scissor, m_Stencil, m_DepthWrite, m_ColorWrite[4];
        GLint m_DepthFunction;
    };
}
