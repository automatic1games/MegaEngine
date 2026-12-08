#include "MaterialEditor.h"
#include "GraphNode.h"

#include <imgui.h>
#include <algorithm>

namespace
{
    using Graph = GraphEditorDelegate;

    void InitializeGraph(Graph& graph, const Ref<Mega::Material>& mat)
    {
        graph.Reset();
        const auto color = graph.CreateNode(Graph::Color, ImVec2(30, 30));
        const auto& c = mat->GetDiffuseColor();
        graph.EditNode(color).color = { c.r, c.g, c.b, c.a };
        graph.AddLink(color, 0, 0, Graph::BaseColor);

        const auto roughness = graph.CreateNode(Graph::Float1, ImVec2(30, 180));
        graph.EditNode(roughness).value = mat->GetRoughnessValue();
        graph.AddLink(roughness, 0, 0, Graph::RoughnessValue);

        const auto metallic = graph.CreateNode(Graph::Float1, ImVec2(30, 330));
        graph.EditNode(metallic).value = mat->GetMetallicValue();
        graph.AddLink(metallic, 0, 0, Graph::MetallicValue);

        auto addTexture = [&](const Ref<Mega::Texture>& texture, Graph::MaterialPin pin, float y)
            {
                if (!texture) return;
                const auto node = graph.CreateNode(Graph::Texture, ImVec2(310, y));
                graph.EditNode(node).texture = texture;
                graph.AddLink(node, 0, 0, pin);
            };
        addTexture(mat->GetDiffuse(), Graph::BaseTexture, 0);
        addTexture(mat->GetNormal(), Graph::NormalTexture, 225);
        addTexture(mat->GetRoughness(), Graph::RoughnessTexture, 450);
        addTexture(mat->GetMetallic(), Graph::MetallicTexture, 675);
        if (graph.GetNodeCount() == 4)
            graph.CreateNode(Graph::Texture, ImVec2(310, 0));
        graph.ClearDirty();
    }

    void ApplyGraph(const Graph& graph, const Ref<Mega::Material>& mat)
    {
        // Unconnected texture pins clear the corresponding map. Constant pins
        // retain their last material value when disconnected.
        const auto getTexture = [&](Graph::MaterialPin pin) -> Ref<Mega::Texture>
            {
                const auto* node = graph.GetSource(pin);
                return node ? node->texture : Ref<Mega::Texture>{};
            };
        const auto diffuse = getTexture(Graph::BaseTexture);
        const auto normal = getTexture(Graph::NormalTexture);
        const auto roughness = getTexture(Graph::RoughnessTexture);
        const auto metallic = getTexture(Graph::MetallicTexture);
        if (mat->GetDiffuse() != diffuse) mat->SetDiffuseTexture(diffuse);
        if (mat->GetNormal() != normal) mat->SetNormalTexture(normal);
        if (mat->GetRoughness() != roughness) mat->SetRoughnessTexture(roughness);
        if (mat->GetMetallic() != metallic) mat->SetMetallicTexture(metallic);

        if (const auto* color = graph.GetSource(Graph::BaseColor))
        {
            auto& c = mat->GetDiffuseColor();
            c.r = color->color[0]; c.g = color->color[1];
            c.b = color->color[2]; c.a = color->color[3];
        }
        if (const auto* value = graph.GetSource(Graph::RoughnessValue))
            mat->GetRoughnessValue() = (std::clamp)(value->value, 0.0f, 1.0f);
        if (const auto* value = graph.GetSource(Graph::MetallicValue))
        {
            const float scalar = (std::clamp)(value->value, 0.0f, 1.0f);
            if (mat->GetMetallicValue() != scalar) mat->SetMetallicValue(scalar);
        }
    }
}

void MegaEditor::MaterialEditor::DrawMaterialEditor(bool& open, const Ref<Mega::Material>& mat)
{
    if (!open) return;
    static GraphEditor::Options options;
    static GraphEditor::ViewState viewState;
    static Graph delegate;
    static GraphEditor::FitOnScreen fit = GraphEditor::Fit_None;
    static Ref<Mega::Material> activeMaterial{};
    static unsigned int newNodeOffset = 0;

    if (!ImGui::Begin("Material Editor", &open))
    {
        ImGui::End();
        return;
    }
    if (!mat)
    {
        activeMaterial = {};
        delegate.Reset();
        ImGui::TextUnformatted("No material selected.");
        ImGui::End();
        return;
    }
    if (activeMaterial != mat)
    {
        activeMaterial = mat;
        InitializeGraph(delegate, mat);
        viewState = GraphEditor::ViewState{};
        fit = GraphEditor::Fit_AllNodes;
        newNodeOffset = 0;
    }

    if (ImGui::Button("Add node")) ImGui::OpenPopup("Add material node");
    if (ImGui::BeginPopup("Add material node"))
    {
        auto add = [&](Graph::NodeType type)
            {
                const float d = static_cast<float>((newNodeOffset++ % 8) * 28);
                delegate.CreateNode(type, ImVec2(-viewState.mPosition.x + 30.0f + d,
                    -viewState.mPosition.y + 35.0f + d));
            };
        if (ImGui::MenuItem("Texture")) add(Graph::Texture);
        if (ImGui::MenuItem("Float1")) add(Graph::Float1);
        if (ImGui::MenuItem("Color")) add(Graph::Color);
        ImGui::EndPopup();
    }
    ImGui::SameLine();
    if (ImGui::Button("Delete selected")) delegate.DeleteSelectedNodes();
    ImGui::SameLine();
    if (ImGui::Button("Fit all nodes")) fit = GraphEditor::Fit_AllNodes;
    ImGui::SameLine();
    if (ImGui::Button("Fit selected nodes")) fit = GraphEditor::Fit_SelectedNodes;

    ImGui::TextUnformatted("Connect matching pin colors. Select a node control to edit it.");
    if (!delegate.GetError().empty())
        ImGui::TextWrapped("%s", delegate.GetError().c_str());

    // ImGuizmo supports always-visible pin labels through this option.
    options.mDrawIONameOnHover = false;
    GraphEditor::Show(delegate, options, viewState, true, &fit);
    delegate.DrawNodeEditors();
    if (delegate.ConsumeDirty()) ApplyGraph(delegate, mat);
    ImGui::End();
}
