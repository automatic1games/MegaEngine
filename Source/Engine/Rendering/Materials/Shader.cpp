#include "Shader.h"
#include "Rendering/Backends/OpenGL/OpenGLShader.h"

Ref<Mega::Shader> Mega::Shader::Create(const char* vertexShaderPath, const char* fragmentShaderPath, const char* geometryShaderPath)
{
	return CreateRef<OpenGLShader>(vertexShaderPath, fragmentShaderPath, geometryShaderPath, false);
}

Ref<Mega::Shader> Mega::Shader::CreateFromSource(const char* vertexSrc, const char* fragmentSrc, const char* geometrySrc)
{
	return CreateRef<OpenGLShader>(vertexSrc, fragmentSrc, geometrySrc, true);
}
