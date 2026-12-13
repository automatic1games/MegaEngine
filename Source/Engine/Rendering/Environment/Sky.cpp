#include "Sky.h"
#include "Rendering/Targets/CubemapRenderTarget.h"
#include "Rendering/RenderStateScope.h"
#include "Rendering/Renderer3D.h"

Mega::Sky::Sky(const Ref<Texture>& hdriTexture, uint environmentResolution, uint irradianceResolution) : m_HDRITexture(hdriTexture),
	m_EnvironmentResolution(environmentResolution), m_IrradianceResolution(irradianceResolution)
{
	if (!hdriTexture || !environmentResolution || !irradianceResolution)
		throw std::invalid_argument("Invalid sky parameters");

	CreateGeometry();
}

void Mega::Sky::SetHDRI(const Ref<Texture>& texture)
{
	if (!texture) 
		throw std::invalid_argument("Invalid HDRI texture");

	if (m_HDRITexture == texture) return;

	m_HDRITexture = texture;
	Invalidate();
}

void Mega::Sky::Generate(const Ref<Shader>& conversionShader, const Ref<Shader>& irradianceShader)
{
	if (!m_Dirty) return;

	if (!m_HDRITexture || !conversionShader || !irradianceShader)
		throw std::invalid_argument("Invalid sky resources");

	CubemapSpecs environmentSpecs{}, irradianceSpecs{};
	environmentSpecs.Size = m_EnvironmentResolution;
	irradianceSpecs.Size = m_IrradianceResolution;

	auto environment = Texture::CreateCubemap(environmentSpecs);
	auto irradiance = Texture::CreateCubemap(irradianceSpecs);

	if (!environment || !irradiance)
		throw std::runtime_error("Failed to create sky cubemaps");

	CaptureCubemap(conversionShader, m_HDRITexture, environment, m_EnvironmentResolution, "u_EquirectMap", CaptureSource::Texture2D);
	CaptureCubemap(irradianceShader, environment, irradiance, m_IrradianceResolution, "u_EnvironmentMap", CaptureSource::Cubemap);

	m_EnvironmentMap = environment;
	m_IrradianceMap = irradiance;
	m_Dirty = false;
}

void Mega::Sky::Render(const Ref<Shader>& skyShader, const Mat4x4& view, const Mat4x4& projection)
{
	if (!skyShader || !m_EnvironmentMap)
	{
		std::cout << "Sky shader or environment map is invalid!\n";
		return;
	}

	RenderStateSpecification state;
	state.DepthTest = false;
	state.DepthWrite = false;
	state.DepthFunction = DepthComparison::GreaterEqual;
	state.CullFace = false;

	auto scope = RenderStateScope::Create(state);

	skyShader->UseShader();
	skyShader->SetMat4("u_View", view);
	skyShader->SetMat4("u_Projection", projection);
	skyShader->SetInt("u_EnvironmentMap", 0);

	m_EnvironmentMap->BindCubemapTexture(0);
	Renderer3D::GetRendererAPI()->DrawIndexed(m_VAO);
}

void Mega::Sky::CreateGeometry()
{
	float vertices[] = {
		-1,-1,-1, 1,-1,-1, 1,1,-1, -1,1,-1,
		-1,-1, 1, 1,-1, 1, 1,1, 1, -1,1, 1
	};

	uint indices[] = {
		0,3,2, 2,1,0, 4,5,6, 6,7,4,
		0,4,7, 7,3,0, 1,2,6, 6,5,1,
		0,1,5, 5,4,0, 3,7,6, 6,2,3
	};

	m_VAO = VertexArray::Create();
	m_VAO->Bind();
	m_VBO = VertexBuffer::Create(vertices, sizeof(vertices));
	m_VBO->SetLayout({ { ShaderDataType::Float3, "aPos" } });
	m_IBO = IndexBuffer::Create(indices, 36);
	m_VAO->AddVertexBuffer(m_VBO);
	m_VAO->SetIndexBuffer(m_IBO);
	m_VAO->Unbind();
}

void Mega::Sky::CaptureCubemap(const Ref<Shader>& shader, const Ref<Texture>& source, const Ref<Texture>& destination, uint resolution, 
	const char* samplerName, CaptureSource sourceType)
{
	const glm::vec3 o(0.0f);

	const std::array<glm::mat4, 6> views = {
		glm::lookAt(o, glm::vec3(1,0,0), glm::vec3(0,-1,0)),
		glm::lookAt(o, glm::vec3(-1,0,0), glm::vec3(0,-1,0)),
		glm::lookAt(o, glm::vec3(0, 1,0), glm::vec3(0,0, 1)),
		glm::lookAt(o, glm::vec3(0,-1,0), glm::vec3(0,0,-1)),
		glm::lookAt(o, glm::vec3(0,0, 1), glm::vec3(0,-1,0)),
		glm::lookAt(o, glm::vec3(0,0,-1), glm::vec3(0,-1,0))
	};

	const glm::mat4 captureProjection = glm::perspective(glm::radians(90.0f), 1.0f, 0.1f, 10.0f);
	RenderStateSpecification state;
	state.DepthTest = false;
	state.DepthWrite = false;
	state.CullFace = false;
	auto scope = RenderStateScope::Create(state);
	auto target = CubemapRenderTarget::Create(resolution);
	target->Begin();
	shader->UseShader();
	shader->SetInt(samplerName, 0);
	shader->SetMat4("u_Projection", captureProjection);

	m_VAO->Bind();

	for (uint32_t i = 0; i < 6; ++i)
	{
		target->BindFace(*destination, static_cast<CubemapFace>(i));
		target->Clear();

		shader->UseShader();
		shader->SetMat4("u_View", views[i]);

		if (sourceType == CaptureSource::Texture2D)
			source->BindTexture(0);
		else
			source->BindCubemapTexture(0);

		Renderer3D::GetRendererAPI()->DrawIndexed(m_VAO);
	}

	m_VAO->Unbind();
	target->End();
}
