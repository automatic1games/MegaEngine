#include "Skybox.h"
#include "FileSystem/EnginePaths.h"

Mega::Skybox::Skybox()
{
	m_VAO = VertexArray::Create();
	m_VAO->Bind();
	m_VBO = VertexBuffer::Create(vertices, sizeof(vertices));
	m_VBO->SetLayout({
		{ ShaderDataType::Float3, "aPos" }
		});

	m_IBO = IndexBuffer::Create(indices, 36);
	m_VAO->AddVertexBuffer(m_VBO);
	m_VAO->SetIndexBuffer(m_IBO);
	m_VAO->Unbind();

	m_SkyboxShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Skybox.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Skybox.frag").string().c_str(), nullptr);

	m_SkyboxMaterial = CreateRef<Mega::Material>(m_SkyboxShader);
	m_Faces = {
		"Resources/EditorContent/Skybox/T_Cubemap_Sky_PartlyCloudy_right.png",
		"Resources/EditorContent/Skybox/T_Cubemap_Sky_PartlyCloudy_left.png",
		"Resources/EditorContent/Skybox/T_Cubemap_Sky_PartlyCloudy_top.png",
		"Resources/EditorContent/Skybox/T_Cubemap_Sky_PartlyCloudy_bottom.png",
		"Resources/EditorContent/Skybox/T_Cubemap_Sky_PartlyCloudy_front.png",
		"Resources/EditorContent/Skybox/T_Cubemap_Sky_PartlyCloudy_back.png"
	};
	m_SkyboxMaterial->SetCubemapTexture(Mega::Texture::CreateCubemap(m_Faces));
}

Mega::Skybox::Skybox(const std::vector<String>& faces)
{
	m_VAO = VertexArray::Create();
	m_VAO->Bind();
	m_VBO = VertexBuffer::Create(vertices, sizeof(vertices));
	m_VBO->SetLayout({
		{ ShaderDataType::Float3, "aPos" }
		});

	m_IBO = IndexBuffer::Create(indices, 36);
	m_VAO->AddVertexBuffer(m_VBO);
	m_VAO->SetIndexBuffer(m_IBO);
	m_VAO->Unbind();

	m_SkyboxShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Skybox.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Skybox.frag").string().c_str(), nullptr);

	m_SkyboxMaterial = CreateRef<Mega::Material>(m_SkyboxShader);
	m_SkyboxMaterial->SetCubemapTexture(Mega::Texture::CreateCubemap(faces));
}
