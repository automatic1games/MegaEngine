#pragma once

#include <GraphEditor.h>
#include "Core/EditorUtils.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

struct GraphEditorDelegate : public GraphEditor::Delegate
{
    enum NodeType { Texture, Float1, Color, Output };
    enum MaterialPin {
        BaseColor, BaseTexture, NormalTexture, RoughnessValue,
        RoughnessTexture, MetallicValue, MetallicTexture, PinCount
    };
    using NodeIndex = GraphEditor::NodeIndex;
    using SlotIndex = GraphEditor::SlotIndex;
    static constexpr NodeIndex InvalidNode = static_cast<NodeIndex>(-1);

    struct Node
    {
        NodeType type;
        float x, y;
        bool mSelected = false;
        Ref<Mega::Texture> texture{};
        float value = 0.5f;
        std::array<float, 4> color{ 1.0f, 1.0f, 1.0f, 1.0f };
    };

    GraphEditorDelegate() { Reset(); }

    void Reset()
    {
        mNodes.clear();
        mLinks.clear();
        mNodes.push_back({ Output, 650.0f, 40.0f }); // index 0 is permanent
        mPressed = mPending = mEditing = InvalidNode;
        mRemovedLink.reset();
        mError.clear();
        mDirty = false;
    }

    NodeIndex CreateNode(NodeType type, ImVec2 position)
    {
        if (type == Output) return 0;
        mNodes.push_back({ type, position.x, position.y });
        return mNodes.size() - 1;
    }

    Node& EditNode(NodeIndex index) { mDirty = true; return mNodes[index]; }

    const Node* GetSource(MaterialPin pin) const
    {
        for (const auto& link : mLinks)
            if (link.mOutputNodeIndex == 0 && link.mOutputSlotIndex == static_cast<SlotIndex>(pin))
                return &mNodes[link.mInputNodeIndex];
        return nullptr;
    }

    bool ConsumeDirty() { const bool dirty = mDirty; mDirty = false; return dirty; }
    void ClearDirty() { mDirty = false; }

    // ImGuizmo calls AllowedLink(destination, source). Its Link field names
    // are reversed relative to the visual direction: mInputNodeIndex is source.
    bool AllowedLink(NodeIndex from, NodeIndex to) override
    {
        return from == 0 && to > 0 && to < mNodes.size();
    }

    void AddLink(NodeIndex source, SlotIndex sourceSlot, NodeIndex target, SlotIndex targetSlot) override
    {
        if (!AllowedLink(target, source) || sourceSlot != 0 || targetSlot >= PinCount)
            return;
        const auto type = mNodes[source].type;
        const auto pin = static_cast<MaterialPin>(targetSlot);
        const auto expected = pin == BaseColor ? Color :
            (pin == RoughnessValue || pin == MetallicValue) ? Float1 : Texture;
        if (type != expected)
        {
            mError = "Incompatible connection: use the matching pin type.";
            // ImGuizmo removes an occupied input before calling AddLink.
            // Restore it if the replacement is rejected during this drag.
            if (mRemovedLink && mRemovedLink->mOutputNodeIndex == target &&
                mRemovedLink->mOutputSlotIndex == targetSlot)
            {
                mLinks.push_back(*mRemovedLink);
                mRemovedLink.reset();
                mDirty = true;
            }
            return;
        }
        mLinks.erase(std::remove_if(mLinks.begin(), mLinks.end(), [&](const GraphEditor::Link& link) {
            return link.mOutputNodeIndex == target && link.mOutputSlotIndex == targetSlot;
            }), mLinks.end());
        mLinks.push_back({ source, sourceSlot, target, targetSlot });
        mRemovedLink.reset();
        mError.clear();
        mDirty = true;
    }

    void DelLink(GraphEditor::LinkIndex index) override
    {
        if (index >= mLinks.size()) return;
        mRemovedLink = mLinks[index];
        mLinks.erase(mLinks.begin() + index);
        mDirty = true;
    }

    void SelectNode(NodeIndex index, bool selected) override { mNodes[index].mSelected = selected; }

    void MoveSelectedNodes(const ImVec2 delta) override
    {
        // A click on a node control must not also drag the graph node.
        if (mPressed != InvalidNode) return;
        for (auto& node : mNodes)
            if (node.mSelected) { node.x += delta.x; node.y += delta.y; }
    }

    void DeleteSelectedNodes()
    {
        for (size_t i = mNodes.size(); i-- > 1; )
        {
            if (!mNodes[i].mSelected) continue;
            mLinks.erase(std::remove_if(mLinks.begin(), mLinks.end(), [&](const GraphEditor::Link& link) {
                return link.mInputNodeIndex == i || link.mOutputNodeIndex == i;
                }), mLinks.end());
            for (auto& link : mLinks)
            {
                if (link.mInputNodeIndex > i) --link.mInputNodeIndex;
                if (link.mOutputNodeIndex > i) --link.mOutputNodeIndex;
            }
            mNodes.erase(mNodes.begin() + i);
            mDirty = true;
        }
        mPressed = mPending = mEditing = InvalidNode;
        mRemovedLink.reset();
    }

    void RightClick(NodeIndex, SlotIndex, SlotIndex) override {}

    const size_t GetTemplateCount() override { return sizeof(mTemplates) / sizeof(mTemplates[0]); }
    const GraphEditor::Template GetTemplate(GraphEditor::TemplateIndex index) override { return mTemplates[index]; }
    const size_t GetNodeCount() override { return mNodes.size(); }
    const GraphEditor::Node GetNode(NodeIndex index) override
    {
        const auto& node = mNodes[index];
        const float width = node.type == Output ? 270.0f : 220.0f;
        const float height = node.type == Output ? 360.0f : node.type == Texture ? 195.0f : 115.0f;
        return { mNames[node.type], static_cast<GraphEditor::TemplateIndex>(node.type),
            ImRect(ImVec2(node.x, node.y), ImVec2(node.x + width, node.y + height)), node.mSelected };
    }
    const size_t GetLinkCount() override { return mLinks.size(); }
    const GraphEditor::Link GetLink(GraphEditor::LinkIndex index) override { return mLinks[index]; }

    // CustomDraw is a draw-list callback, not an ordinary ImGui layout region.
    // Draw the in-node controls here, then open normal ImGui popups / file
    // dialogs after GraphEditor::Show has finished.
    void CustomDraw(ImDrawList* draw, ImRect rect, NodeIndex index) override
    {
        const auto& node = mNodes[index];
        if (node.type == Output) return; // the graph library draws the input pins
        const float w = rect.Max.x - rect.Min.x, h = rect.Max.y - rect.Min.y;
        if (w < 35.0f || h < 22.0f) return;
        draw->PushClipRect(rect.Min, rect.Max, true);
        auto point = [&](float x, float y) { return ImVec2(rect.Min.x + w * x, rect.Min.y + h * y); };
        const ImU32 white = IM_COL32(235, 235, 235, 255);
        if (node.type == Texture)
        {
            if (node.texture)
            {
                const float side = (std::min)(w * 0.55f, h * 0.53f);
                const ImVec2 a = point(0.5f, 0.06f);
                const ImVec2 lo(a.x - side * 0.5f, a.y), hi(a.x + side * 0.5f, a.y + side);
                draw->AddImage((ImTextureID)(uintptr_t)node.texture->GetTextureID(), lo, hi,
                    ImVec2(1, 0), ImVec2(0, 1));
                const auto name = std::filesystem::path(node.texture->GetTexturePath()).filename().string();
                draw->AddText(point(0.05f, 0.64f), white, name.empty() ? "Assigned texture" : name.c_str());
            }
            else draw->AddText(point(0.08f, 0.30f), white, "No texture selected");
            DrawButton(draw, ImRect(point(0.04f, 0.79f), point(node.texture ? 0.70f : 0.96f, 0.98f)),
                index, Browse, "Select texture...");
            if (node.texture)
                DrawButton(draw, ImRect(point(0.72f, 0.79f), point(0.96f, 0.98f)), index, Clear, "Clear");
        }
        else if (node.type == Float1)
        {
            char text[64];
            std::snprintf(text, sizeof(text), "Value: %.3f", node.value);
            DrawButton(draw, ImRect(point(0.06f, 0.28f), point(0.94f, 0.85f)), index, Edit, text);
        }
        else if (node.type == Color)
        {
            const auto c = node.color;
            draw->AddRectFilled(point(0.08f, 0.07f), point(0.92f, 0.46f),
                ImGui::ColorConvertFloat4ToU32(ImVec4(c[0], c[1], c[2], c[3])), 3.0f);
            DrawButton(draw, ImRect(point(0.06f, 0.51f), point(0.94f, 0.96f)), index, Edit, "Edit RGBA...");
        }
        draw->PopClipRect();
    }

    // Call once after GraphEditor::Show(), in its parent ImGui window.
    void DrawNodeEditors()
    {
        if (!ImGui::IsMouseDown(0))
        {
            mPressed = InvalidNode;
            mRemovedLink.reset();
        }
        if (mPending != InvalidNode)
        {
            const auto index = mPending;
            mPending = InvalidNode;
            if (index < mNodes.size())
            {
                auto& node = mNodes[index];
                if (mPendingAction == Browse)
                {
                    const auto path = MegaEditor::EditorUtils::OpenFileDialog(
                        L"Texture files", L"*.png;*.jpg;*.jpeg;*.bmp;*.tga;*.hdr",
                        "Texture files | *.png *.jpg *.jpeg *.bmp *.tga *.hdr");
                    if (!path.empty())
                    {
                        try
                        {
                            auto texture = Mega::Texture::Create(path);
                            if (texture && texture->GetTextureID() != 0)
                            {
                                node.texture = texture;
                                mDirty = true;
                                mError.clear();
                            }
                            else mError = "Could not load the selected texture.";
                        }
                        catch (const std::exception& e) { mError = e.what(); }
                    }
                }
                else if (mPendingAction == Clear) { node.texture = {}; mDirty = true; mError.clear(); }
                else
                {
                    mEditing = index;
                    ImGui::OpenPopup("Edit material node");
                }
            }
        }
        if (ImGui::BeginPopup("Edit material node"))
        {
            if (mEditing < mNodes.size())
            {
                auto& node = mNodes[mEditing];
                if (node.type == Float1)
                {
                    ImGui::SetNextItemWidth(200.0f);
                    if (ImGui::DragFloat("Value", &node.value, 0.01f)) mDirty = true;
                }
                else if (node.type == Color)
                {
                    if (ImGui::ColorPicker4("RGBA", node.color.data())) mDirty = true;
                }
            }
            if (ImGui::Button("Done")) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
    }

    const std::string& GetError() const { return mError; }

private:
    enum Action { Browse, Clear, Edit };
    void DrawButton(ImDrawList* draw, const ImRect& rect, NodeIndex index, Action action, const char* text)
    {
        const ImRect clip(draw->GetClipRectMin(), draw->GetClipRectMax());
        const auto mouse = ImGui::GetMousePos();
        const bool hovered = rect.Contains(mouse) && clip.Contains(mouse) &&
            ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem);
        if (hovered && ImGui::IsMouseClicked(0)) { mPressed = index; mPressedAction = action; }
        if (hovered && ImGui::IsMouseReleased(0) && mPressed == index && mPressedAction == action)
        {
            mPending = index;
            mPendingAction = action;
        }
        draw->AddRectFilled(rect.Min, rect.Max, hovered ? IM_COL32(80, 105, 135, 255) : IM_COL32(55, 66, 82, 255), 3.0f);
        const auto size = ImGui::CalcTextSize(text);
        const ImVec2 pos(rect.Min.x + (std::max)(3.0f, (rect.Max.x - rect.Min.x - size.x) * 0.5f),
            rect.Min.y + (std::max)(0.0f, (rect.Max.y - rect.Min.y - size.y) * 0.5f));
        draw->PushClipRect(rect.Min, rect.Max, true);
        draw->AddText(pos, IM_COL32(245, 245, 245, 255), text);
        draw->PopClipRect();
    }

    static inline const char* mNames[] = { "Texture", "Float1", "Color", "Material Output" };
    static inline const char* mTexturePins[] = { "Texture" };
    static inline const char* mFloatPins[] = { "Float1" };
    static inline const char* mColorPins[] = { "RGBA" };
    static inline const char* mMaterialPins[] = { "Base Color", "Base Color Texture", "Normal Texture", "Roughness", "Roughness Texture", "Metallic", "Metallic Texture" };
    static inline ImU32 mTextureColors[] = { IM_COL32(95, 170, 230, 255) };
    static inline ImU32 mFloatColors[] = { IM_COL32(95, 210, 135, 255) };
    static inline ImU32 mColorColors[] = { IM_COL32(245, 190, 85, 255) };
    static inline ImU32 mMaterialColors[] = { mColorColors[0], mTextureColors[0], mTextureColors[0], mFloatColors[0], mTextureColors[0], mFloatColors[0], mTextureColors[0] };
    static inline const GraphEditor::Template mTemplates[] = {
        { IM_COL32(95, 170, 230, 255), IM_COL32(38, 48, 62, 255), IM_COL32(48, 60, 75, 255), 0, nullptr, nullptr, 1, mTexturePins, mTextureColors },
        { IM_COL32(95, 210, 135, 255), IM_COL32(38, 52, 45, 255), IM_COL32(48, 65, 55, 255), 0, nullptr, nullptr, 1, mFloatPins, mFloatColors },
        { IM_COL32(245, 190, 85, 255), IM_COL32(57, 48, 37, 255), IM_COL32(70, 60, 47, 255), 0, nullptr, nullptr, 1, mColorPins, mColorColors },
        { IM_COL32(180, 185, 195, 255), IM_COL32(44, 46, 53, 255), IM_COL32(57, 60, 69, 255), PinCount, mMaterialPins, mMaterialColors, 0, nullptr, nullptr }
    };

    std::vector<Node> mNodes;
    std::vector<GraphEditor::Link> mLinks;
    std::optional<GraphEditor::Link> mRemovedLink;
    NodeIndex mPressed = InvalidNode, mPending = InvalidNode, mEditing = InvalidNode;
    Action mPressedAction = Edit, mPendingAction = Edit;
    bool mDirty = false;
    std::string mError;
};
