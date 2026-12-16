#pragma once

#include <ImGuizmo.h>

#include "EditorCamera.h"

#include "layer/Layer.h"
#include "render/Views.h"

namespace Core
{

class EditorLayer : public Layer
{
public:
    EditorLayer();
    ~EditorLayer() = default;

    void OnAttach() override;
    void OnDetach() override;

    void OnEvent(Event& e) override;
    void OnUpdate(float dt) override;
    void OnImGuiRender() override;

private:
    void SetSelectedEntity(entt::entity selectedEntity);
    void Viewport();
    void Inspector();
    void Hierarchy();

private:
    std::unique_ptr<FrameBuffer> m_frameBuffer;
    EditorCamera m_editorCamera;

    // gizmo state
    entt::entity m_selectedEntity = entt::null;
    float m_rotationCache[3];
    ImGuizmo::OPERATION m_gizmoOperation = ImGuizmo::TRANSLATE;
    ImGuizmo::MODE m_gizmoMode = ImGuizmo::WORLD;

    // Viewport State
    ImVec2 m_viewportSize = { 0.0f, 0.0f };
    ImVec2 m_lastMousePos = { -1.0f, -1.0f };
    bool m_viewportFocused = false;
    bool m_viewportHovered = false;
};

} // namespace Core