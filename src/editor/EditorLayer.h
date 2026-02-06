#pragma once

#include "layer/Layer.h"
#include "render/FrameBuffer.h"
#include "render/Light.h"
#include "Camera.h"
#include <imgui.h>

namespace Core::Editor
{

// Chỉ chứa thông tin "Nhìn thế nào" và "Vẽ vào đâu"
struct RenderView
{
    CameraData Camera;
    std::vector<Core::LightData> Lights;
    FrameBuffer* TargetBuffer;
};

class EditorLayer : public Layer
{
public:
    EditorLayer();
    virtual ~EditorLayer() = default;

    void OnAttach() override;
    void OnDetach() override;

    void OnUpdate(float dt) override;
    void OnImGuiRender() override;
    void OnEvent(Event& e) override;

private:
    Scope<Camera> m_editorCamera;
    
    // Editor sở hữu Framebuffer để vẽ Scene vào đó
    Scope<FrameBuffer> m_frameBuffer;

    // Viewport State
    ImVec2 m_viewportSize = { 0.0f, 0.0f };
    bool m_viewportFocused = false;
    bool m_viewportHovered = false;
};

} // namespace Core::Editor