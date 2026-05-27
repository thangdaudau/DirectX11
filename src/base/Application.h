#pragma once

// Systems
#include "render/Direct3D.h"
#include "render/Renderer.h"
#include "render/Views.h"
#include "scene/Scene.h"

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
    
    GLFWwindow*     GetNativeWindow() const { return m_window; }
    Direct3D*       GetDirect3D() const { return m_direct3D.get(); }
    Renderer*       GetRenderer() const { return m_renderer.get(); }
    Scene*          GetScene() const { return m_scene.get(); }
    
    // Misc
    std::pair<int, int> GetWindowPos();
    std::pair<int, int> GetWindowSize();
    
    // --- RENDER VIEW QUEUE ---
    // Layer sẽ gọi hàm này để đăng ký vẽ
    void SubmitRenderView(RenderView&& view) { m_renderViews.push_back(std::forward<RenderView>(view)); }
    void ClearRenderViews() { m_renderViews.clear(); }

private:
    bool Init(const std::string& name);
    void GLFWCallbackSetup();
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
    
    Scope<Scene> m_scene = nullptr;
    std::vector<RenderView> m_renderViews;
};

Application* CreateApplication();

} // namespace Core