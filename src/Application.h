#pragma once

#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h> 

// Systems
#include "render/Direct3D.h"
#include "render/Renderer.h"
#include "render/FrameBuffer.h"

// Data
#include "editor/EditorLayer.h"
#include "editor/Scene.h"
#include "editor/Camera.h" 

// Layers
#include "layer/LayerStack.h"
#include "layer/ImGuiLayer.h"

namespace Core
{

class Application
{
public:
    Application(const std::string& name = "My Game Engine");
    virtual ~Application();

    static Application& Get() { return *s_instance; }

    void Run();
    
    virtual void OnUpdate(float dt) = 0;
    virtual void OnEvent(class Event& e);

    void PushLayer(Scope<Layer>&& layer);
    void PushOverlay(Scope<Layer>&& overlay);

    GLFWwindow* GetNativeWindow() { return m_window; }
    std::pair<int, int> GetWindowSize();
    
    // System Accessors
    Direct3D* GetDirect3D() const { return m_direct3D.get(); }
    Renderer* GetRenderer() const { return m_renderer.get(); }
    
    // Data Accessors
    Editor::Scene* GetEditorScene() const { return m_editorScene.get(); }
    ImGuiLayer* GetImGuiLayer() { return m_imGuiLayer; }

    // --- RENDER VIEW QUEUE ---
    // Layer sẽ gọi hàm này để đăng ký vẽ
    void SubmitRenderView(const Editor::RenderView& view) { m_editorRenderViews.push_back(view); }
    
    const std::vector<Editor::RenderView>& GetRenderViews() const { return m_editorRenderViews; }
    void ClearRenderViews() { m_editorRenderViews.clear(); }

private:
    bool Init(const std::string& name);
    void GLFWCallbacksSetup();
    void Shutdown();
    
    bool OnWindowClose(class WindowCloseEvent& e);
    bool OnWindowResize(class WindowResizeEvent& e);

private:
    static Application* s_instance;

    GLFWwindow* m_window = nullptr;
    bool m_isRunning = true;
    float m_lastFrameTime = 0.0f;
    
    Scope<Direct3D> m_direct3D = nullptr;
    Scope<Renderer> m_renderer = nullptr;

    LayerStack m_layerStack;
    ImGuiLayer* m_imGuiLayer = nullptr; 
    
    Scope<Editor::Scene> m_editorScene = nullptr;
    std::vector<Editor::RenderView> m_editorRenderViews;
};

Application* CreateApplication();

} // namespace Core