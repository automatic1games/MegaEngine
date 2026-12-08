#include "PropertiesPanel.h"
#include "UI/CustomParameters.h"
#include "Utils/DebugTools.h"
#include "Components/CoreComponents.h"
#include "Components/RenderComponents.h"
#include "Components/LightComponents.h"
#include "Scene/Entity.h"
#include "UI/ImGuiExtension.h"
#include "FileSystem/EnginePaths.h"
#include "Rendering/Renderer3D.h"
#include "Core/EditorUtils.h"
#include "UI/MaterialEditor.h"

#include <imgui.h>

MegaEditor::PropertiesPanel::PropertiesPanel(const char* name, EditorContext& context) : m_Name(name), m_Context(context)
{
	m_Context.AddEntitySelectionListener([this](Mega::Entity newEntity)
		{
			m_SelectedEntity = newEntity;
			m_ShowMaterialEditor = false;
			m_EditMaterialOverride = false;
			m_SelectedMaterialIndex = 0;
		});
}

MegaEditor::PropertiesPanel::~PropertiesPanel()
{

}

void MegaEditor::PropertiesPanel::RenderPanel()
{
	ImGuiTreeNodeFlags defaultFlags = ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_DefaultOpen;

	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 6.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

	ImGui::Begin(m_Name.c_str());

	if (m_SelectedEntity)
	{
		ImGui::Dummy(ImVec2(0.0f, 3.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(70.0f, 7.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 0.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
		if (ImGui::Extension::ButtonCenteredOnLine("Add Component", 0.5f))
		{
			ImGui::OpenPopup("AddComponentPopup");
		}
		ImGui::PopStyleVar(3);
		ImGui::Dummy(ImVec2(0.0f, 3.0f));

		ImGuiWindowFlags popupFlags = ImGuiWindowFlags_NoMove;

		if (ImGui::BeginPopup("AddComponentPopup", popupFlags))
		{
			if (ImGui::Button("Static Mesh"))
			{
				Ref<Mega::StaticMesh> sm = CreateRef<Mega::StaticMesh>();
				m_SelectedEntity.AddComponent<StaticMeshComponent>(sm);
			}

			if (ImGui::Button("Box Collider"))
			{
				Ref<Mega::BoxCollider> collider = CreateRef<Mega::BoxCollider>();
				m_SelectedEntity.AddComponent<BoxColliderComponent>(collider);
			}

			ImGui::EndPopup();
		}

		if (m_SelectedEntity.HasComponent<TransformComponent>())
		{
			PushTreeNodeStyle();

			bool transformTree = ImGui::TreeNodeEx("Transform", defaultFlags);

			PopTreeNodeStyle();

			if (transformTree)
			{
				EditorUI::CustomParameters::Float3(&m_SelectedEntity.GetComponent<TransformComponent>().Position, "Location");
				EditorUI::CustomParameters::Float3(&m_SelectedEntity.GetComponent<TransformComponent>().Rotation, "Rotation");
				EditorUI::CustomParameters::Float3(&m_SelectedEntity.GetComponent<TransformComponent>().Scale, "Scale");
				ImGui::TreePop();
			}

			if (m_SelectedEntity.HasComponent<PointLightComponent>())
			{
				auto& pointLight = m_SelectedEntity.GetComponent<PointLightComponent>();
				pointLight.Position = m_SelectedEntity.GetComponent<TransformComponent>().Position;
				Mega::Renderer3D::UpdatePointLight(m_SelectedEntity.GetHandle(), pointLight);
			}

			if (m_SelectedEntity.HasComponent<SpotLightComponent>())
			{
				auto& spotLight = m_SelectedEntity.GetComponent<SpotLightComponent>();
				const auto& transform = m_SelectedEntity.GetComponent<TransformComponent>();

				spotLight.Position = transform.Position;
				glm::quat rotation = glm::quat(glm::radians(transform.Rotation));
				spotLight.Direction = glm::normalize(rotation * glm::vec3(0.0f, 0.0f, -1.0f));
				Mega::Renderer3D::UpdateSpotLight(m_SelectedEntity.GetHandle(), spotLight);
			}

		}

		if (m_SelectedEntity.HasComponent<StaticMeshComponent>())
		{
			auto& smc = m_SelectedEntity.GetComponent<StaticMeshComponent>();

			PushTreeNodeStyle();
			bool staticMeshTree = ImGui::TreeNodeEx("Static Mesh", defaultFlags);
			PopTreeNodeStyle();

			if (staticMeshTree)
			{
				ImVec2 originalPos = ImGui::GetCursorPos();
				bool modelButton = ImGui::ImageButton(std::to_string(m_SelectedEntity.GetComponent<IdComponent>().GetId()).c_str(),
					(ImTextureID)(uintptr_t)MegaEditor::EditorUtils::GetMeshIcon(), { 64.0f, 64.0f }, { 1, 0 }, { 0, 1 });

				ImGui::SameLine();
				ImGui::SetCursorPosY(originalPos.y + 32.0f);
				const char* modelName = smc.StaticMesh ? smc.StaticMesh->GetModelName().c_str() : "No model selected";
				ImGui::Extension::TextWithBackground(modelName);

				if (ImGui::Button("Load 3D Model") || modelButton)
				{
					String utf8Path = EditorUtils::OpenFileDialog(L"3D Model", L"*.gltf\0*.glb\0*.fbx\0*obj\0*.dae",
						"3D Model | *.gltf\0*.glb\0*.fbx\0*obj\0*.dae");
					ME_EDITOR_TRACE("Dialog returned: [{0}] (len={1})", utf8Path, utf8Path.size());
					if (!utf8Path.empty())
			{
						try
				{
							Ref<Mega::StaticMesh> loadedMesh = CreateRef<Mega::StaticMesh>(utf8Path);
							m_SelectedEntity.AddComponent<StaticMeshComponent>(loadedMesh);
				}
						catch (const std::exception& e)
				{
							ME_EDITOR_ERROR("Failed to load model: {}", e.what());
						}
						catch (...)
					{
							ME_EDITOR_ERROR("Failed to load model: unknown exception");
							}
						}
						}

				ImGui::TreePop();
			}

			PushTreeNodeStyle();

			bool materialTree = ImGui::TreeNodeEx("Material", defaultFlags);

			PopTreeNodeStyle();

			if (materialTree)
			{
				auto& smc = m_SelectedEntity.GetComponent<StaticMeshComponent>();
				for (size_t i = 0; i < smc.StaticMesh->GetMaterials().size(); i++)
				{
					ImGui::PushID(static_cast<int>(i));
					ImGui::ImageButton(std::to_string(i).c_str(), (ImTextureID)(uintptr_t)MegaEditor::EditorUtils::GetFileIcon(),
						{ 64.0f, 64.0f }, { 1, 0 }, { 0, 1 });

					if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
					{
						m_SelectedMaterialIndex = i;
						m_ShowMaterialEditor = true;
					}
					ImGui::PopID();
				}
				ImGui::TreePop();
			}
		}

		if (m_SelectedEntity.HasComponent<DirectionalLightComponent>())
		{
			PushTreeNodeStyle();

			bool dirLightTree = ImGui::TreeNodeEx("Directional Light Settings", defaultFlags);

			PopTreeNodeStyle();

			if (dirLightTree)
			{
				EditorUI::CustomParameters::Float3(&Mega::Renderer3D::GetDirectionalLight().Direction, "Direction");
				EditorUI::CustomParameters::Float1(&Mega::Renderer3D::GetDirectionalLight().Intensity, "Intensity");
				ImGui::ColorPicker3("Color", &Mega::Renderer3D::GetDirectionalLight().Color.r);
				ImGui::TreePop();
			}
		}

		if (m_SelectedEntity.HasComponent<PointLightComponent>())
		{
			PushTreeNodeStyle();

			bool pointLightTree = ImGui::TreeNodeEx("Point Light Settings", defaultFlags);

			PopTreeNodeStyle();

			auto& pointLight = m_SelectedEntity.GetComponent<PointLightComponent>();
			if (pointLightTree)
			{
				bool changed = false;
				changed |= EditorUI::CustomParameters::Float3(&pointLight.Color, "Color");
				changed |= EditorUI::CustomParameters::Float1(&pointLight.Intensity, "Intensity");
				changed |= EditorUI::CustomParameters::Float1(&pointLight.Linear, "Linear");
				changed |= EditorUI::CustomParameters::Float1(&pointLight.Quadratic, "Quadratic");
				changed |= EditorUI::CustomParameters::Float1(&pointLight.Constant, "Constant");

				if (changed)
					Mega::Renderer3D::UpdatePointLight(m_SelectedEntity.GetHandle(), pointLight);

				ImGui::TreePop();
			}
		}

		if (m_SelectedEntity.HasComponent<SpotLightComponent>())
		{
			PushTreeNodeStyle();

			bool spotLightTree = ImGui::TreeNodeEx("Spot Light Settings", defaultFlags);

			PopTreeNodeStyle();

			auto& spotLight = m_SelectedEntity.GetComponent<SpotLightComponent>();
			if (spotLightTree)
			{
				bool changed = false;
				changed |= EditorUI::CustomParameters::Float3(&spotLight.Color, "Color");
				changed |= EditorUI::CustomParameters::Float1(&spotLight.Intensity, "Intensity");
				changed |= EditorUI::CustomParameters::Float1(&spotLight.Constant, "Constant");
				changed |= EditorUI::CustomParameters::Float1(&spotLight.Linear, "Linear");
				changed |= EditorUI::CustomParameters::Float1(&spotLight.Quadratic, "Quadratic");
				changed |= EditorUI::CustomParameters::Float1(&spotLight.CutOff, "CutOff");
				changed |= EditorUI::CustomParameters::Float1(&spotLight.OuterCutOff, "OuterCutOff");

				if (changed)
					Mega::Renderer3D::UpdateSpotLight(m_SelectedEntity.GetHandle(), spotLight);

				ImGui::TreePop();
			}
		}

		if (m_SelectedEntity.HasComponent<SkyboxComponent>())
		{
			PushTreeNodeStyle();

			bool skyboxTree = ImGui::TreeNodeEx("Skybox", defaultFlags);

			PopTreeNodeStyle();

			if (skyboxTree)
			{
				ImGui::TreePop();
			}
		}

		if (m_SelectedEntity.HasComponent<PostProcessComponent>())
		{
			PushTreeNodeStyle();

			bool postProcessTree = ImGui::TreeNodeEx("Post Processing", defaultFlags);

			PopTreeNodeStyle();

			if (postProcessTree)
			{
				ImGui::SetCursorPosX(0.0f);
				if (ImGui::TreeNodeEx("Color Grading", ImGuiTreeNodeFlags_Framed))
				{
					EditorUI::CustomParameters::Float1(&Mega::Renderer3D::GetPostProcessSettings().Gamma, "Gamma");
					ImGui::TreePop();
				}

				ImGui::SetCursorPosX(0.0f);
				if (ImGui::TreeNodeEx("Anti-Aliasing", ImGuiTreeNodeFlags_Framed))
				{
					EditorUI::CustomParameters::Checkbox(&Mega::Renderer3D::GetPostProcessSettings().EnableFXAA, "Enable FXAA");
					ImGui::TreePop();
				}

				ImGui::SetCursorPosX(0.0f);
				if (ImGui::TreeNodeEx("Ambient Occlusion", ImGuiTreeNodeFlags_Framed))
				{
					EditorUI::CustomParameters::Checkbox(&Mega::Renderer3D::GetPostProcessSettings().EnableSSAO, "Enable SSAO");
					EditorUI::CustomParameters::Int1(&Mega::Renderer3D::GetPostProcessSettings().AmbientOcclusionKernelSize, "Kernel Size");
					EditorUI::CustomParameters::Float1(&Mega::Renderer3D::GetPostProcessSettings().AmbientOcclusionIntensity, "Intensity");
					EditorUI::CustomParameters::Float1(&Mega::Renderer3D::GetPostProcessSettings().AmbientOcclusionRadius, "Radius");
					EditorUI::CustomParameters::Float1(&Mega::Renderer3D::GetPostProcessSettings().AmbientOcclusionBias, "Bias");
					ImGui::TreePop();
				}
				ImGui::TreePop();
			}
		}

		if (m_SelectedEntity.HasComponent<BoxColliderComponent>())
		{
			auto& box = m_SelectedEntity.GetComponent<BoxColliderComponent>();

			PushTreeNodeStyle();
			bool boxColliderTree = ImGui::TreeNodeEx("Box Collider", defaultFlags);
			PopTreeNodeStyle();

			if (boxColliderTree)
			{
				bool enableEdit = box.Collider && box.Collider->GetEnableComponentEdit();
				bool isHighlighted = enableEdit;

				if (isHighlighted)
				{
					ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.29f, 0.47f, 0.85f, 1.00f));
					ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.31f, 0.53f, 0.98f, 1.00f));
				}

				if (ImGui::Extension::LabeledImageButton("Edit Collider", "BoxColliderEdit",
					(ImTextureID)(uintptr_t)MegaEditor::EditorUtils::GetEditIcon(), { 32.0f, 32.0f }, { 0, 0 }, { 1, 1 }))
				{
					if (box.Collider)
					{
						enableEdit = !enableEdit;
						box.Collider->SetEnableComponentEdit(enableEdit);
					}
				}

				if (isHighlighted)
				{
					ImGui::PopStyleColor(2);
				}

				EditorUI::CustomParameters::Float3(&box.Position, "Position", &enableEdit);
				EditorUI::CustomParameters::Float3(&box.Rotation, "Rotation", &enableEdit);
				EditorUI::CustomParameters::Float3(&box.Size, "Size", &enableEdit);

				static const char* motionType[]{ "Static", "Kinematic", "Dynamic" };
				static int selectedType = static_cast<int>(box.MotionType);
				if (ImGui::Extension::Combo(&selectedType, "Motion Type", motionType, IM_ARRAYSIZE(motionType)))
				{
					auto newType = static_cast<JPH::EMotionType>(selectedType);

					if (box.MotionType != newType)
					{
						box.MotionType = newType;
						if (box.Collider)
							box.Collider->SetMotionType(newType);
					}
				}

				ImGui::TreePop();
			}
		}
	}
	else
	{
		ImGui::Dummy({ 0.0f, 4.0f });
		ImGui::Extension::TextDisabledCenteredOnLine("Select any entity to view details", 0.5f, 1.15f);
	}

	if (m_ShowMaterialEditor)
	{
		auto& smc = m_SelectedEntity.GetComponent<StaticMeshComponent>();

		if (smc.StaticMesh)
		{
			const auto& materials = smc.StaticMesh->GetMaterials();

			if (m_SelectedMaterialIndex < materials.size())
			{
				MaterialEditor::DrawMaterialEditor(m_ShowMaterialEditor, materials[m_SelectedMaterialIndex]);
			}
			else
			{
				m_ShowMaterialEditor = false;
			}
		}
		else
		{
			m_ShowMaterialEditor = false;
		}
	}

	ImGui::End();
	ImGui::PopStyleVar(2);
}

void MegaEditor::PropertiesPanel::SetDragStrangth(const float& strength)
{
	m_DragStrength = strength;
}

void MegaEditor::PropertiesPanel::PushTreeNodeStyle()
{
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(4.0f, 2.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 7.0f));
}

void MegaEditor::PropertiesPanel::PopTreeNodeStyle()
{
	ImGui::PopStyleVar(2);
}


