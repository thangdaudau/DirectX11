#include "EditorLayer.h"
#include "Application.h"

namespace Core::Editor
{

EditorLayer::EditorLayer() : Layer("EditorLayer") {}

void EditorLayer::OnAttach()
{
    auto [width, height] = Application::Get().GetWindowSize();
    m_viewportSize = {(float)width, (float)height};
    // 1. Init FrameBuffer
    FrameBufferDesc fbDesc;
    fbDesc.Width = width;
    fbDesc.Height = height;
    m_frameBuffer = CreateScope<FrameBuffer>(Application::Get().GetDirect3D(), fbDesc);
    
    // 2. Init Camera (Scope)
    m_editorCamera = CreateScope<Editor::Camera>(width, height);
    m_editorCamera->SetPosition({ 13.0f, 13.0f, -13.0f });
    m_editorCamera->SetLookAt({0.0f, 0.0f, 0.0f});
}

void EditorLayer::OnDetach() {}

void EditorLayer::OnUpdate(float dt)
{
    // 1. Resize Framebuffer logic
    const auto& spec = m_frameBuffer->GetSpecification();
    if (m_viewportSize.x > 0.0f && m_viewportSize.y > 0.0f &&
        (spec.Width != (int)m_viewportSize.x || spec.Height != (int)m_viewportSize.y))
    {
        m_frameBuffer->Resize((int)m_viewportSize.x, (int)m_viewportSize.y);
        m_editorCamera->OnResize((int)m_viewportSize.x, (int)m_viewportSize.y);
    }

    // 2. Update Camera
    if (m_viewportFocused || m_viewportHovered) 
        m_editorCamera->OnUpdate(dt);

    // 3. SUBMIT xuống Application
    RenderView view;
    view.Camera = m_editorCamera->BuildData();
    view.Lights = Application::Get().GetEditorScene()->CollectLights();
    view.TargetBuffer = m_frameBuffer.get();
    
    Application::Get().SubmitRenderView(view);
}

void EditorLayer::OnImGuiRender()
{
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{ 0, 0 });
    ImGui::Begin("Viewport");

    m_viewportFocused = ImGui::IsWindowFocused();
    m_viewportHovered = ImGui::IsWindowHovered();

    m_viewportSize = ImGui::GetContentRegionAvail();

    // Render Texture từ FBO lên ImGui
    uint64_t textureID = (uint64_t)m_frameBuffer->GetShaderResourceView();
    ImGui::Image((ImTextureID)textureID, ImVec2{ m_viewportSize.x, m_viewportSize.y });

    ImGui::End();
    ImGui::PopStyleVar();
}

void EditorLayer::OnEvent(Event& e) {}

} // namespace Core