#include "Renderer3D.h"
#include "FileSystem/EnginePaths.h"
#include "Components/RenderComponents.h"
#include "Geometry/PrimitiveShapes.h"

#include <algorithm>
#include <cfloat>
#include <limits>

Mega::Renderer3D::Renderer3DData	Mega::Renderer3D::s_Data;
Mega::ViewMode						Mega::Renderer3D::s_ViewMode = Mega::ViewMode::Lit;
Ref<Mega::Grid>						Mega::Renderer3D::s_Grid = nullptr;
Ref<Mega::UniformBuffer>			Mega::Renderer3D::s_ShadowUniformBuffer = nullptr;
Scope<Mega::Quad>					Mega::Renderer3D::s_ScreenQuad = nullptr;

const Ref<Mega::Framebuffer>& Mega::Renderer3D::GetMainFramebuffer() { return s_Data.MainFramebuffer; }
const Ref<Mega::Material>& Mega::Renderer3D::GetDefaultMaterial() { return s_Data.DefaultMaterial; }
const Ref<Mega::GBuffer>& Mega::Renderer3D::GetGBuffer() { return s_Data.gBuffer; }
const Ref<Mega::ShadowMask>& Mega::Renderer3D::GetShadowMask() { return s_Data.ShadowMask; }
const Scope<Mega::RendererAPI>& Mega::Renderer3D::GetRendererAPI() { return s_Data.RendererAPI; }

Ref<Mega::Shader> Mega::Renderer3D::GetLitShader() { return s_Data.LitShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetGBufferShader() { return s_Data.GBufferShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetShadowMaskShader() { return s_Data.ShadowMaskShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetAlbedoVisShader() { return s_Data.AlbedoVisShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetNormalVisShader() { return s_Data.NormalVisShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetPositionVisShader() { return s_Data.PositionVisShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetRoughnessVisShader() { return s_Data.RoughnessVisShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetMetallicVisShader() { return s_Data.MetallicVisShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetAmbientOcclusionVisShader() { return s_Data.AmbientOcclusionVisShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetSSAOShader() { return s_Data.SSAOShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetSSAOBlurShader() { return s_Data.SSAOBlurShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetFXAAShader() { return s_Data.FXAAShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetEquirectCubemapShader() { return s_Data.EquirectCubemapShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetEnvironmentShader() { return s_Data.EnvironmentShader; }
Ref<Mega::Shader> Mega::Renderer3D::IrradianceConvolutionShader() { return s_Data.IrradianceConvolutionShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetDepthShader() { return s_Data.DepthShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetShadowShader() { return s_Data.ShadowDepthShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetDebugCascadeLevelsShader() { return s_Data.DebugCascadeLevelsShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetLightShader() { return s_Data.LightShader; }
Ref<Mega::Shader> Mega::Renderer3D::GetGridShader() { return s_Data.GridShader; }

float Mega::Renderer3D::s_GridSize = 10.0f;
void Mega::Renderer3D::SetGridSize(const float& gridSize) { s_GridSize = gridSize; }
void Mega::Renderer3D::SetActiveViewMode(const ViewMode& viewMode) { s_ViewMode = viewMode; }
void Mega::Renderer3D::SetPostProcessComponent(const PostProcessComponent& postProcess) { s_Data.PostProcessing = postProcess; }

void Mega::Renderer3D::AddPointLight(Mega::Entity entity, const PointLightComponent& pointLight)
{
	auto it = std::find_if(s_Data.PointLights.begin(), s_Data.PointLights.end(), [entity](const PointLight& light) { return light.Handle == entity; });

	if (it != s_Data.PointLights.end())
	{
		it->Component = pointLight;
		return;
	}

	s_Data.PointLights.push_back({ entity, pointLight });
}

void Mega::Renderer3D::DestroyPointLight(Mega::Entity entity)
{
	auto it = std::find_if(s_Data.PointLights.begin(), s_Data.PointLights.end(), [entity](const PointLight& light) { return light.Handle == entity; });

	if (it != s_Data.PointLights.end())
	{
		s_Data.PointLights.erase(it);
	}
}

void Mega::Renderer3D::AddSpotLight(Entity entity, const SpotLightComponent& spotLight)
{
	auto it = std::find_if(s_Data.SpotLights.begin(), s_Data.SpotLights.end(), [entity](const SpotLight& light) { return light.Handle == entity; });

	if (it != s_Data.SpotLights.end())
	{
		it->Component = spotLight;
		return;
	}

	s_Data.SpotLights.push_back({ entity, spotLight });
}

void Mega::Renderer3D::DestroySpotLight(Entity entity)
{
	auto it = std::find_if(s_Data.SpotLights.begin(), s_Data.SpotLights.end(), [entity](const SpotLight& light) { return light.Handle == entity; });

	if (it != s_Data.SpotLights.end())
	{
		s_Data.SpotLights.erase(it);
	}
}

void Mega::Renderer3D::UpdatePointLight(Mega::Entity entity, const PointLightComponent& pointLight)
{
	if (PointLightComponent* light = GetPointLight(entity))
		*light = pointLight;
}

void Mega::Renderer3D::UpdateSpotLight(Entity entity, const SpotLightComponent& spotLight)
{
	if (SpotLightComponent* light = GetSpotLight(entity))
		*light = spotLight;
}

void Mega::Renderer3D::ClearPointLights()
{
	s_Data.PointLights.clear();
}

void Mega::Renderer3D::ClearSpotLights()
{
	s_Data.SpotLights.clear();
}

void Mega::Renderer3D::Init()
{
	ME_CORE_TRACE("Renderer3D::Init()");
	ME_CORE_TRACE("Renderer3D::Init start");

	s_Data.RendererAPI = RendererAPI::Create();
	ME_ASSERT(s_Data.RendererAPI, "Assertion Failed: RendererAPI is null!");
	s_Data.RendererAPI->Init();

	ME_CORE_TRACE("Creating LitShader...");
	s_Data.LitShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Base.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Lighting/Lit.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating GBufferShader...");
	s_Data.GBufferShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/GBuffer/GBuffer.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/GBuffer/GBuffer.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating ShadowMaskShader...");
	s_Data.ShadowMaskShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Shadows/ShadowMask.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Shadows/ShadowMask.frag").string().c_str(), nullptr);

#pragma region Visualization Shaders

	// --- Visualization Shaders ---
	ME_CORE_TRACE("Creating AlbedoVisShader...");
	s_Data.AlbedoVisShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Base.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Debug/AlbedoVis.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating NormalVisShader...");
	s_Data.NormalVisShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Base.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Debug/NormalVis.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating PositionVisShader...");
	s_Data.PositionVisShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Base.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Debug/PositionVis.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating RoughnessVisShader...");
	s_Data.RoughnessVisShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Base.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Debug/RoughnessVis.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating MetallicVisShader...");
	s_Data.MetallicVisShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Base.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Debug/MetallicVis.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating AmbientOcclusionVisShader...");
	s_Data.AmbientOcclusionVisShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Base.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Debug/AmbientOcclusionVis.frag").string().c_str(), nullptr);

	s_Data.DebugCascadeLevelsShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Base.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Debug/DebugCascadeLevels.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating DepthShader...");
	s_Data.DepthShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Base.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Debug/DepthVis.frag").string().c_str(), nullptr);

#pragma endregion

	ME_CORE_TRACE("Creating SSAOShader...");
	s_Data.SSAOShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Base.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/AO/SSAO.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating SSAOBlurShader...");
	s_Data.SSAOBlurShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Base.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/AO/SSAO_Blur.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating FXAAShader...");
	s_Data.FXAAShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Base.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/PostProcess/FXAA.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating EquirectCubemapShader...");
	s_Data.EquirectCubemapShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Cubemap.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Environment/EquirectCubemap.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating EnvironmentShader...");
	s_Data.EnvironmentShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Environment/EnvironmentMap.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Environment/EnvironmentMap.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating IrradianceConvolutionShader...");
	s_Data.IrradianceConvolutionShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Common/Cubemap.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Lighting/IrradianceConvolution.frag").string().c_str(), nullptr);

	ME_CORE_TRACE("Creating ShadowMapShader...");
	s_Data.ShadowDepthShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Shadows/ShadowMap.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Shadows/ShadowMap.frag").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Shadows/ShadowMap.geom").string().c_str());
	s_Data.ShadowMap = Mega::ShadowMap::Create(k_ShadowMapResolution);

	s_ShadowUniformBuffer = Mega::UniformBuffer::Create();

	s_Data.LightShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Lighting/Light.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Lighting/Light.frag").string().c_str(), nullptr);
	s_Data.GridShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Debug/Grid.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Debug/Grid.frag").string().c_str(), nullptr);

	s_Data.DebugShapeShader = Shader::Create(Mega::EngineContent::Shaders("GLSL/Source/Debug/DebugShape.vert").string().c_str(),
		Mega::EngineContent::Shaders("GLSL/Source/Debug/DebugShape.frag").string().c_str(), nullptr);

	s_Data.DefaultMaterial = CreateRef<Material>(s_Data.GBufferShader);
	s_Data.DefaultMaterial->SetNormalTexture(Mega::Texture::Create("Resources/EditorContent/Textures/T_FlatNormal.png"));

	s_Data.MainFramebuffer = Mega::Framebuffer::Create({ k_DefaultFramebufferWidth, k_DefaultFramebufferHeight });

	s_Data.gBuffer = Mega::GBuffer::Create();
	s_Data.gBuffer->ResizeGBuffer(s_Data.MainFramebuffer->GetSpecs().Width, s_Data.MainFramebuffer->GetSpecs().Height);

	s_Data.ShadowMask = Mega::ShadowMask::Create();
	s_Data.ShadowMask->ResizeShadowMask(s_Data.MainFramebuffer->GetSpecs().Width, s_Data.MainFramebuffer->GetSpecs().Height);

	s_Data.SSAO = Mega::SSAO::Create();
	s_Data.SSAO->ResizeSSAOBuffer(s_Data.MainFramebuffer->GetSpecs().Width, s_Data.MainFramebuffer->GetSpecs().Height);
	s_Data.SSAO->GenerateSampleKernel();
	s_Data.SSAO->GenerateNoiseTexture();

	s_Data.FXAA = Mega::FXAA::Create();
	s_Data.FXAA->ResizeFXAABuffer(s_Data.MainFramebuffer->GetSpecs().Width, s_Data.MainFramebuffer->GetSpecs().Height);

	s_ScreenQuad = CreateScope<Mega::Quad>();

	s_Data.BoxMesh = CreateRef<Mega::Mesh>(PrimitiveShapes::Box().vertices, PrimitiveShapes::Box().indices);

	ME_ASSERT(s_Data.LitShader, "Assertion Failed: DefaultShader is null after creation!");
	s_Grid = CreateRef<Mega::Grid>();

	s_Data.ShadowMaskShader->UseShader();
	s_Data.ShadowMaskShader->SetInt("u_gPosition", 27);
	s_Data.ShadowMaskShader->SetInt("u_gNormalMetallic", 28);

	s_Data.LitShader->UseShader();
	s_Data.LitShader->SetInt("u_gPosition", 27);
	s_Data.LitShader->SetInt("u_gNormalMetallic", 28);
	s_Data.LitShader->SetInt("u_gAlbedoRough", 29);
	s_Data.LitShader->SetInt("u_ShadowMask", 30);
	s_Data.LitShader->SetInt("u_SSAO", 24);
	s_Data.LitShader->SetInt("u_gAmbientOcclusion", 23);

	s_Data.DepthShader->UseShader();
	s_Data.DepthShader->SetInt("u_gPosition", 27);

	s_Data.AlbedoVisShader->UseShader();
	s_Data.AlbedoVisShader->SetInt("u_gAlbedoRough", 29);

	s_Data.NormalVisShader->UseShader();
	s_Data.NormalVisShader->SetInt("u_gNormalMetallic", 28);

	s_Data.PositionVisShader->UseShader();
	s_Data.PositionVisShader->SetInt("u_gPosition", 27);

	s_Data.RoughnessVisShader->UseShader();
	s_Data.RoughnessVisShader->SetInt("u_gAlbedoRough", 29);

	s_Data.MetallicVisShader->UseShader();
	s_Data.MetallicVisShader->SetInt("u_gNormalMetallic", 28);

	s_Data.AmbientOcclusionVisShader->UseShader();
	s_Data.AmbientOcclusionVisShader->SetInt("u_SSAO", 24);

	s_Data.SSAOShader->UseShader();
	s_Data.SSAOShader->SetInt("u_gPosition", 27);
	s_Data.SSAOShader->SetInt("u_gNormalMetallic", 28);
	s_Data.SSAOShader->SetInt("u_NoiseTexture", 26);

	s_Data.SSAOBlurShader->UseShader();
	s_Data.SSAOBlurShader->SetInt("u_SSAOTexture", 25);

	s_Data.DebugCascadeLevelsShader->UseShader();
	s_Data.DebugCascadeLevelsShader->SetInt("u_gPosition", 27);
}

void Mega::Renderer3D::Shutdown()
{
	s_Data.RenderQueue.clear();
}

void Mega::Renderer3D::BeginScene(const Camera& camera)
{
	BeginScene(camera, s_Data.DirectionalLight);
}

void Mega::Renderer3D::BeginScene(const Camera& camera, const DirectionalLightComponent& directionalLight)
{
	s_Data.RendererAPI->ClearColor({ 0.3f, 0.3f, 0.3f, 1.0f });
	s_Data.RendererAPI->Clear(APIEnum::API_COLOR_BUFFER_BIT | APIEnum::API_DEPTH_BUFFER_BIT | APIEnum::API_STENCIL_BUFFER_BIT);

	s_Data.CameraPosition = camera.GetPosition();
	s_Data.NearPlane = camera.GetNearPlane();
	s_Data.FarPlane = camera.GetFarPlane();
	s_Data.FOV = camera.GetFOV();
	s_Data.AspectRatio = camera.GetAspectRatio();
	s_Data.ViewMatrix = camera.GetViewMatrix();
	s_Data.ProjectionMatrix = camera.GetPerspective();
	s_Data.ViewProjectionMatrix = s_Data.ProjectionMatrix * s_Data.ViewMatrix;
	s_Data.DirectionalLight = directionalLight;

	s_Data.ShadowMap->SetShadowMapProps(s_Data.FOV, s_Data.NearPlane, s_Data.FarPlane, s_Data.AspectRatio, s_Data.ViewMatrix,
		s_Data.DirectionalLight.Direction);
	s_Data.ShadowMap->SetCascadeLevels();

	s_Data.RenderQueue.clear();
	s_Data.DebugShapesQueue.clear();
}

void Mega::Renderer3D::EndScene()
{
	std::sort(s_Data.RenderQueue.begin(), s_Data.RenderQueue.end(), [](const RenderCommand& a, const RenderCommand& b)
		{
			return a.Material->GetShader()->GetID() < b.Material->GetShader()->GetID();
		});

	s_Data.MainFramebuffer->BindFramebuffer();
	ShadowMapPass();
	UpdateSky();
	GeometryPass();
	SSAOPass();
	ShadowMaskPass();
	SkyPass();
	Flush();
	DebugShapesPass();
	FXAAPass();
	s_Data.MainFramebuffer->UnbindFramebuffer();
}

void Mega::Renderer3D::Present(uint width, uint height)
{
	if (width == 0 || height == 0)
		return;

	auto& framebuffer = s_Data.MainFramebuffer;

	s_Data.RendererAPI->BindFramebuffer(APIEnum::API_READ_FRAMEBUFFER, framebuffer->GetID());
	s_Data.RendererAPI->BindFramebuffer(APIEnum::API_DRAW_FRAMEBUFFER, 0);
	s_Data.RendererAPI->ReadBuffer(APIEnum::API_COLOR_ATTACHMENT0);
	s_Data.RendererAPI->DrawBuffer(APIEnum::API_BACK);
	s_Data.RendererAPI->Disable(APIEnum::API_SCISSOR_TEST);
	s_Data.RendererAPI->BlitFramebuffer(0, 0, framebuffer->GetSpecs().Width, framebuffer->GetSpecs().Height, 0, 0, width, height,
		APIEnum::API_COLOR_BUFFER_BIT, APIEnum::API_NEAREST);
	s_Data.RendererAPI->BindFramebuffer(APIEnum::API_FRAMEBUFFER, 0);
	s_Data.RendererAPI->SetViewport(0, 0, width, height);
}

void Mega::Renderer3D::SubmitMesh(const Ref<Mesh>& mesh, const Ref<Material>& material, const TransformComponent& transform)
{
	s_Data.RenderQueue.push_back({ mesh->GetVertexArray(), material, transform.GetTransform(), transform.GetInverseNormal(), nullptr });
}

void Mega::Renderer3D::SubmitMesh(const Ref<Mesh>& mesh, const Ref<Material>& material, const TransformComponent& transform, const Ref<Animator> animator)
{
	s_Data.RenderQueue.push_back({ mesh->GetVertexArray(), material, transform.GetTransform(), transform.GetInverseNormal(), animator });
}

void Mega::Renderer3D::DrawGrid()
{
	s_Data.RendererAPI->Enable(APIEnum::API_BLEND);
	s_Data.RendererAPI->SetDepthFunc(Mega::APIEnum::API_GEQUAL);

	s_Data.GridShader->UseShader();
	s_Data.GridShader->SetMat4("u_ViewProjection", s_Data.ViewProjectionMatrix);
	s_Data.GridShader->SetMat4("u_Model", Mat4x4(1.0f));
	s_Data.GridShader->SetVector3("u_CamPos", s_Data.CameraPosition);
	s_Data.GridShader->SetFloat("u_CellSize", s_GridSize);

	ME_ASSERT(s_Grid, "Assertion Failed: Grid is null, was Renderer3D::Init() called?");
	s_Data.RendererAPI->DrawIndexed(s_Grid->GetVertexArray());

	s_Data.RendererAPI->SetDepthFunc(Mega::APIEnum::API_GREATER);
	s_Data.RendererAPI->Disable(APIEnum::API_BLEND);

}

void Mega::Renderer3D::DrawSkybox(const Ref<Skybox>& skybox)
{
	ME_ASSERT(skybox, "Assertion Failed: Attempted to set a null skybox");
	s_Data.ActiveSkybox = skybox;
}

void Mega::Renderer3D::SetSky(const Ref<Sky>& sky)
{
	s_Data.ActiveSky = sky;
}

void Mega::Renderer3D::SubmitDebugBox(const Mat4x4& worldBoxTransform)
{
	ME_ASSERT(s_Data.BoxMesh, "Assertion Failed: BoxMesh is null, was Renderer3D::Init() called?");

	const Vector3 primitiveSize = s_Data.BoxMesh->GetBoundsSize();
	const Vector3 primitiveCenter = s_Data.BoxMesh->GetBoundsCenter();
	const Vector3 invSize{
		1.0f / std::max(primitiveSize.x, 0.000001f),
		1.0f / std::max(primitiveSize.y, 0.000001f),
		1.0f / std::max(primitiveSize.z, 0.000001f)
	};
	const Vector3 normalizePosition{
		-primitiveCenter.x * invSize.x,
		-primitiveCenter.y * invSize.y,
		-primitiveCenter.z * invSize.z
	};

	const TransformComponent normalizeBox{ normalizePosition,{ 0.0f, 0.0f, 0.0f }, invSize };
	s_Data.DebugShapesQueue.push_back(worldBoxTransform * normalizeBox.GetTransform());
}

void Mega::Renderer3D::SubmitDebugBox(const TransformComponent& transform)
{
	SubmitDebugBox(transform.GetTransform());
}

DirectionalLightComponent& Mega::Renderer3D::GetDirectionalLight()
{
	return s_Data.DirectionalLight;
}

void Mega::Renderer3D::SetDirectionalLight(const DirectionalLightComponent& directionalLight)
{
	s_Data.DirectionalLight = directionalLight;
}

PostProcessComponent& Mega::Renderer3D::GetPostProcessSettings()
{
	return s_Data.PostProcessing;
}

PointLightComponent* Mega::Renderer3D::GetPointLight(Entity entity)
{
	auto it = std::find_if(s_Data.PointLights.begin(), s_Data.PointLights.end(), [entity](const PointLight& light) { return light.Handle == entity; });
	return it != s_Data.PointLights.end() ? &it->Component : nullptr;
}

const std::vector<Mega::PointLight>& Mega::Renderer3D::GetPointLights()
{
	return s_Data.PointLights;
}

SpotLightComponent* Mega::Renderer3D::GetSpotLight(Entity entity)
{
	auto it = std::find_if(s_Data.SpotLights.begin(), s_Data.SpotLights.end(), [entity](const SpotLight& light) { return light.Handle == entity; });
	return it != s_Data.SpotLights.end() ? &it->Component : nullptr;
}

const std::vector<Mega::SpotLight>& Mega::Renderer3D::GetSpotLights()
{
	return s_Data.SpotLights;
}

const Mat4x4& Mega::Renderer3D::GetCameraViewMatrix()
{
	return s_Data.ViewMatrix;
}

const Mat4x4& Mega::Renderer3D::GetCameraProjectionMatrix()
{
	return s_Data.ProjectionMatrix;
}

void Mega::Renderer3D::SetCascadeUniforms(const Ref<Shader>& shader)
{
	const auto& cascadeLevels = s_Data.ShadowMap->GetCascadeLevels();
	shader->SetInt("u_CascadeCount", static_cast<int>(cascadeLevels.size()));
	for (size_t i = 0; i < cascadeLevels.size(); i++)
		shader->SetFloat("u_CascadePlaneDistances[" + std::to_string(i) + "]", cascadeLevels[i]);
}

void Mega::Renderer3D::SetSkeletalAnimationUniforms(const Ref<Shader>& shader, const RenderCommand& cmd, Ref<Animator>& lastBoundAnimator)
{
	if (cmd.Animator)
	{
		if (cmd.Animator != lastBoundAnimator)
		{
			const auto& transforms = cmd.Animator->GetFinalBoneMatrices();
			for (size_t i = 0; i < transforms.size(); i++)
				shader->SetMat4("u_FinalBoneMatrices[" + std::to_string(i) + "]", transforms[i]);
			lastBoundAnimator = cmd.Animator;
		}
	}
	else
	{
		lastBoundAnimator = nullptr;
		for (int i = 0; i < k_MaxBoneMatrices; i++)
			shader->SetMat4("u_FinalBoneMatrices[" + std::to_string(i) + "]", Mat4x4(1.0f));
	}
}

void Mega::Renderer3D::SetPointLightUniforms(const Ref<Shader>& shader, int count)
{
	shader->SetInt("u_NumberOfPointLights", count);
	for (int i = 0; i < count; i++)
	{
		const auto& light = s_Data.PointLights[i].Component;
		const std::string prefix = "u_PointLights[" + std::to_string(i) + "].";
		shader->SetVector3(prefix + "position", light.Position);
		shader->SetVector4(prefix + "color", { light.Color, 1.0f });
		shader->SetFloat(prefix + "intensity", light.Intensity);
		shader->SetFloat(prefix + "constant", light.Constant);
		shader->SetFloat(prefix + "linear", light.Linear);
		shader->SetFloat(prefix + "quadratic", light.Quadratic);
	}
}

void Mega::Renderer3D::SetSpotLightUniforms(const Ref<Shader>& shader, int count)
{
	shader->SetInt("u_NumberOfSpotLights", count);
	for (int i = 0; i < count; i++)
	{
		const auto& light = s_Data.SpotLights[i].Component;
		const std::string prefix = "u_SpotLights[" + std::to_string(i) + "].";
		shader->SetVector3(prefix + "position", light.Position);
		shader->SetVector3(prefix + "direction", light.Direction);
		shader->SetVector4(prefix + "color", { light.Color, 1.0f });
		shader->SetFloat(prefix + "intensity", light.Intensity);
		shader->SetFloat(prefix + "constant", light.Constant);
		shader->SetFloat(prefix + "linear", light.Linear);
		shader->SetFloat(prefix + "quadratic", light.Quadratic);
		shader->SetFloat(prefix + "cutOff", cos(glm::radians(light.CutOff)));
		shader->SetFloat(prefix + "outerCutOff", cos(glm::radians(light.OuterCutOff)));
	}
}

Ref<Mega::Shader> Mega::Renderer3D::BindLitUniforms()
{
	Ref<Shader> shader = s_Data.LitShader;

	shader->UseShader();
	shader->SetInt("u_CascadeCount", s_Data.ShadowMap->GetCascadeLevels().size());
	for (size_t i = 0; i < s_Data.ShadowMap->GetCascadeLevels().size(); i++)
	{
		shader->SetFloat("u_CascadePlaneDistances[" + std::to_string(i) + "]", s_Data.ShadowMap->GetCascadeLevels()[i]);
		shader->SetFloat("u_ShadowWorldTexelSize[" + std::to_string(i) + "]", s_Data.ShadowMap->GetWorldTexelSize());
		shader->SetFloat("u_ShadowDepthRange[" + std::to_string(i) + "]", s_Data.ShadowMap->GetLightDepthRange());
	}
	s_Data.RendererAPI->BindTextureArray(31, s_Data.ShadowMap->GetDepthTexture());
	shader->SetInt("u_ShadowMap", 31);
	shader->SetMat4("u_View", s_Data.ViewMatrix);

	shader->SetVector3("u_ViewPos", s_Data.CameraPosition);
	shader->SetFloat("u_PostProcessSettings.gamma", s_Data.PostProcessing.Gamma);
	shader->SetFloat("u_PostProcessSettings.enableSSAO", s_Data.PostProcessing.EnableSSAO);

	shader->SetVector3("u_DirectionalLight.direction", s_Data.DirectionalLight.Direction);
	shader->SetVector3("u_DirectionalLight.color", s_Data.DirectionalLight.Color);
	shader->SetFloat("u_DirectionalLight.intensity", s_Data.DirectionalLight.Intensity);

	const int numberOfPointLights = std::min(static_cast<int>(s_Data.PointLights.size()), k_MaxPointLights);
	const int numberOfSpotLights = std::min(static_cast<int>(s_Data.SpotLights.size()), k_MaxSpotLights);
	SetPointLightUniforms(shader, numberOfPointLights);
	SetSpotLightUniforms(shader, numberOfSpotLights);

	s_Data.SSAO->BindSSAOBlurTexture();

	const bool hasIrradiance = s_Data.ActiveSky && s_Data.ActiveSky->GetIrradianceMap();
	shader->SetInt("u_HasIrradianceMap", hasIrradiance ? 1 : 0);
	if (hasIrradiance)
	{
		shader->SetInt("u_IrradianceMap", k_IrradianceTextureUnit);
		s_Data.ActiveSky->GetIrradianceMap()->BindCubemapTexture(k_IrradianceTextureUnit);
	}

	return shader;
}

Ref<Mega::Shader> Mega::Renderer3D::BindDepthUniforms()
{
	Ref<Shader> shader = s_Data.DepthShader;
	shader->UseShader();
	shader->SetMat4("u_Projection", s_Data.ProjectionMatrix);
	shader->SetFloat("u_Near", 0.1f);
	shader->SetFloat("u_Far", 1000.0f);
	return shader;
}

Ref<Mega::Shader> Mega::Renderer3D::BindDebugCascadeUniforms()
{
	Ref<Shader> shader = s_Data.DebugCascadeLevelsShader;
	shader->UseShader();
	shader->SetMat4("u_View", s_Data.ViewMatrix);
	SetCascadeUniforms(shader);
	return shader;
}

void Mega::Renderer3D::Flush()
{
	s_Data.RendererAPI->SetViewport(0, 0, s_Data.MainFramebuffer->GetSpecs().Width, s_Data.MainFramebuffer->GetSpecs().Height);
	s_Data.RendererAPI->ClearColor({ 0.3f, 0.3f, 0.3f, 1.0f });
	s_Data.RendererAPI->Clear(APIEnum::API_COLOR_BUFFER_BIT | APIEnum::API_DEPTH_BUFFER_BIT | APIEnum::API_STENCIL_BUFFER_BIT);

	Ref<Shader> activeShader;

	switch (s_ViewMode)
	{
	case ViewMode::Lit:
		activeShader = BindLitUniforms();
		break;

	case ViewMode::Depth:
		activeShader = BindDepthUniforms();
		break;

	case ViewMode::Albedo:
		activeShader = s_Data.AlbedoVisShader;
		activeShader->UseShader();
		break;

	case ViewMode::Normal:
		activeShader = s_Data.NormalVisShader;
		activeShader->UseShader();
		break;

	case ViewMode::Position:
		activeShader = s_Data.PositionVisShader;
		activeShader->UseShader();
		break;

	case ViewMode::Roughness:
		activeShader = s_Data.RoughnessVisShader;
		activeShader->UseShader();
		break;

	case ViewMode::Metallic:
		activeShader = s_Data.MetallicVisShader;
		activeShader->UseShader();
		break;

	case ViewMode::AmbientOcclusion:
		activeShader = s_Data.AmbientOcclusionVisShader;
		activeShader->UseShader();
		break;

	case ViewMode::DebugCascadeLevels:
		activeShader = BindDebugCascadeUniforms();
		break;

	default:
		ME_ASSERT(false, "Assertion Failed: Unhandled ViewMode in Renderer3D::Flush()");
		break;
	}

	s_Data.RendererAPI->Disable(APIEnum::API_DEPTH_TEST);
	s_Data.RendererAPI->DrawIndexed(s_ScreenQuad->GetVertexArray());
	s_Data.RendererAPI->Enable(APIEnum::API_DEPTH_TEST);

	s_Data.RenderQueue.clear();

	s_Data.gBuffer->ReadGBuffer();
	s_Data.gBuffer->DrawGBuffer(s_Data.MainFramebuffer->GetID());
	s_Data.gBuffer->BlitGBuffer();
}

void Mega::Renderer3D::GeometryPass()
{
	static Ref<Animator> lastBoundAnimator = nullptr;

	s_Data.RendererAPI->ClearColor({ 0.0f, 0.0f, 0.0f, 1.0f });
	s_Data.gBuffer->ClearGBuffer();

	s_Data.gBuffer->BindGBuffer();
	s_Data.gBuffer->ClearGBuffer();
	s_Data.RendererAPI->Disable(APIEnum::API_BLEND);
	s_Data.GBufferShader->UseShader();

	for (auto& cmd : s_Data.RenderQueue)
	{
		cmd.Material->BindMaterial(s_Data.GBufferShader);
		s_Data.GBufferShader->SetMat4("u_ViewProjection", s_Data.ViewProjectionMatrix);
		s_Data.GBufferShader->SetMat3("u_InverseNormal", cmd.InverseNormal);
		s_Data.GBufferShader->SetMat4("u_Model", cmd.Transform);
		SetSkeletalAnimationUniforms(s_Data.GBufferShader, cmd, lastBoundAnimator);
		s_Data.RendererAPI->DrawIndexed(cmd.VAO);
	}

	s_Data.gBuffer->UnbindGBuffer();
	s_Data.RendererAPI->Clear(APIEnum::API_COLOR_BUFFER_BIT | APIEnum::API_DEPTH_BUFFER_BIT | APIEnum::API_STENCIL_BUFFER_BIT);
}

void Mega::Renderer3D::SSAOPass()
{
	s_Data.SSAO->BindSSAOBuffer();
	s_Data.RendererAPI->Clear(APIEnum::API_COLOR_BUFFER_BIT);
	s_Data.SSAOShader->UseShader();

	for (uint i = 0; i < 64; i++)
		s_Data.SSAOShader->SetVector3("u_Samples[" + std::to_string(i) + "]", s_Data.SSAO->GetKernel()[i]);

	s_Data.SSAOShader->SetInt("u_KernelSize", s_Data.PostProcessing.AmbientOcclusionKernelSize);
	s_Data.SSAOShader->SetFloat("u_Radius", s_Data.PostProcessing.AmbientOcclusionRadius);
	s_Data.SSAOShader->SetFloat("u_Bias", s_Data.PostProcessing.AmbientOcclusionBias);
	s_Data.SSAOShader->SetFloat("u_Intensity", s_Data.PostProcessing.AmbientOcclusionIntensity);
	s_Data.SSAOShader->SetVector2("u_ScreenDimensions", { s_Data.MainFramebuffer->GetSpecs().Width, s_Data.MainFramebuffer->GetSpecs().Height });
	s_Data.SSAOShader->SetMat4("u_Projection", s_Data.ProjectionMatrix);

	s_Data.gBuffer->BindGBufferPositionNormal();
	s_Data.SSAO->BindNoiseTexture();

	s_Data.RendererAPI->Disable(APIEnum::API_DEPTH_TEST);
	s_Data.RendererAPI->DrawIndexed(s_ScreenQuad->GetVertexArray());
	s_Data.RendererAPI->Enable(APIEnum::API_DEPTH_TEST);

	s_Data.SSAO->UnbindSSAOBuffer();

	s_Data.SSAO->BindSSAOBlurBuffer();
	s_Data.RendererAPI->Clear(APIEnum::API_COLOR_BUFFER_BIT);
	s_Data.SSAOBlurShader->UseShader();

	s_Data.SSAO->BindSSAOTexture();

	s_Data.RendererAPI->Disable(APIEnum::API_DEPTH_TEST);
	s_Data.RendererAPI->DrawIndexed(s_ScreenQuad->GetVertexArray());
	s_Data.RendererAPI->Enable(APIEnum::API_DEPTH_TEST);

	s_Data.SSAO->UnbindSSAOBlurBuffer();
}

void Mega::Renderer3D::FXAAPass()
{
	if (s_Data.PostProcessing.EnableFXAA)
	{
		s_Data.FXAA->BindFXAABuffer();

		constexpr uint sceneColorUnit = 0;
		s_Data.FXAAShader->UseShader();
		s_Data.FXAA->BindSceneTexture(s_Data.MainFramebuffer->GetColorAttachment(), sceneColorUnit);
		s_Data.FXAAShader->SetInt("u_SceneColor", sceneColorUnit);

		s_Data.RendererAPI->Disable(APIEnum::API_DEPTH_TEST);
		s_Data.RendererAPI->DrawIndexed(s_ScreenQuad->GetVertexArray());
		s_Data.RendererAPI->Enable(APIEnum::API_DEPTH_TEST);

		s_Data.FXAA->UnbindFXAABuffer();

		s_Data.FXAA->BlitToFramebuffer(s_Data.MainFramebuffer->GetID());
	}
	s_Data.MainFramebuffer->BindFramebuffer();
}

void Mega::Renderer3D::ShadowMaskPass()
{
	s_Data.gBuffer->BindGBufferPositionNormal();
	s_Data.ShadowMask->BindShadowMask();
	s_Data.RendererAPI->Clear(APIEnum::API_DEPTH_BUFFER_BIT);
	s_Data.ShadowMaskShader->UseShader();
	s_Data.ShadowMaskShader->SetFloat("u_FarPlane", s_Data.FarPlane);
	s_Data.ShadowMaskShader->SetMat4("u_View", s_Data.ViewMatrix);
	s_Data.ShadowMaskShader->SetVector3("u_LightDirection", s_Data.DirectionalLight.Direction);
	SetCascadeUniforms(s_Data.ShadowMaskShader);
	s_Data.RendererAPI->BindTextureArray(31, s_Data.ShadowMap->GetDepthTexture());
	s_Data.ShadowMaskShader->SetInt("u_ShadowMap", 31);

	s_Data.RendererAPI->Clear(APIEnum::API_COLOR_BUFFER_BIT);

	s_Data.RendererAPI->Disable(APIEnum::API_DEPTH_TEST);
	s_Data.RendererAPI->DrawIndexed(s_ScreenQuad->GetVertexArray());
	s_Data.RendererAPI->Enable(APIEnum::API_DEPTH_TEST);

	s_Data.ShadowMask->UnbindShadowMask();
	s_Data.gBuffer->BindGBufferAlbedo();
	s_Data.MainFramebuffer->BindFramebuffer();
}

void Mega::Renderer3D::SkyboxPass()
{
	if (!s_Data.ActiveSkybox)
		return;

	const Mat4x4 viewNoTranslation = Mat4x4(Mat3x3(s_Data.ViewMatrix));
	const Mat4x4 skyboxViewProjection = s_Data.ProjectionMatrix * viewNoTranslation;

	s_Data.RendererAPI->SetDepthFunc(Mega::APIEnum::API_GEQUAL);
	s_Data.ActiveSkybox->GetMaterial()->BindMaterial();
	s_Data.ActiveSkybox->GetShader()->UseShader();
	s_Data.ActiveSkybox->GetShader()->SetMat4("u_ViewProjection", skyboxViewProjection);
	s_Data.RendererAPI->DrawIndexed(s_Data.ActiveSkybox->GetVertexArray());
	s_Data.RendererAPI->SetDepthFunc(Mega::APIEnum::API_GREATER);

	s_Data.ActiveSkybox = nullptr;
}

void Mega::Renderer3D::SkyPass()
{
	if (!s_Data.ActiveSky)
		return;

	s_Data.ActiveSky->Render(s_Data.EnvironmentShader, Mat4x4(Mat3x3(s_Data.ViewMatrix)), s_Data.ProjectionMatrix);
}

void Mega::Renderer3D::UpdateSky()
{
	if (s_Data.ActiveSky && s_Data.ActiveSky->IsDirty())
		s_Data.ActiveSky->Generate(s_Data.EquirectCubemapShader, s_Data.IrradianceConvolutionShader);
}

void Mega::Renderer3D::DebugShapesPass()
{
	if (s_Data.DebugShapesQueue.empty())
		return;

	s_Data.RendererAPI->Enable(APIEnum::API_BLEND);
	s_Data.RendererAPI->SetDepthFunc(Mega::APIEnum::API_GEQUAL);

	s_Data.DebugShapeShader->UseShader();
	s_Data.DebugShapeShader->SetMat4("u_ViewProjection", s_Data.ViewProjectionMatrix);
	s_Data.DebugShapeShader->SetVector4("u_WireColor", { 0.0f, 1.0f, 0.0f, 1.0f });
	s_Data.DebugShapeShader->SetVector4("u_FaceColor", { 0.0f, 0.0f, 0.0f, 0.0f });
	s_Data.DebugShapeShader->SetFloat("u_LineWidth", 2.0f);

	ME_ASSERT(s_Data.BoxMesh, "Assertion Failed: BoxMesh is null, was Renderer3D::Init() called?");

	for (const auto& modelMatrix : s_Data.DebugShapesQueue)
	{
		s_Data.DebugShapeShader->SetMat4("u_Model", modelMatrix);
		s_Data.RendererAPI->DrawIndexed(s_Data.BoxMesh->GetVertexArray());
	}

	s_Data.RendererAPI->SetDepthFunc(Mega::APIEnum::API_GREATER);
	s_Data.RendererAPI->Disable(APIEnum::API_BLEND);

	s_Data.DebugShapesQueue.clear();
}

void Mega::Renderer3D::ShadowMapPass()
{
	const auto lightMatrices = s_Data.ShadowMap->GetLightSpaceMatrices();

	s_Data.RendererAPI->SetDepthFunc(Mega::APIEnum::API_LESS);
	s_Data.RendererAPI->ClearDepth(1.0f);

	s_Data.ShadowMap->BindShadowMap();
	s_ShadowUniformBuffer->BindUniformBuffer();
	for (size_t i = 0; i < lightMatrices.size(); i++)
		s_Data.RendererAPI->BufferSubData(Mega::APIEnum::API_UNIFORM_BUFFER, i * sizeof(Mat4x4), sizeof(Mat4x4), &lightMatrices[i]);
	s_ShadowUniformBuffer->UnbindUniformBuffer();

	s_Data.RendererAPI->CullFace(Mega::APIEnum::API_BACK);
	s_Data.ShadowDepthShader->UseShader();

	for (auto& cmd : s_Data.RenderQueue)
	{
		s_Data.ShadowDepthShader->SetMat4("u_Model", cmd.Transform);
		s_Data.RendererAPI->DrawIndexed(cmd.VAO);
	}

	s_Data.RendererAPI->CullFace(Mega::APIEnum::API_FRONT);
	s_Data.ShadowMap->UnbindShadowMap();
	s_Data.RendererAPI->SetDepthFunc(Mega::APIEnum::API_GREATER);
	s_Data.RendererAPI->ClearDepth(0.0f);
}

void Mega::Renderer3D::OnViewportResize(uint width, uint height)
{
	if (width == s_Data.MainFramebuffer->GetSpecs().Width && height == s_Data.MainFramebuffer->GetSpecs().Height) return;
	s_Data.MainFramebuffer->ResizeFramebuffer(width, height);
	s_Data.gBuffer->ResizeGBuffer(width, height);
	s_Data.ShadowMask->ResizeShadowMask(width, height);
	s_Data.SSAO->ResizeSSAOBuffer(width, height);
	s_Data.FXAA->ResizeFXAABuffer(width, height);
}
