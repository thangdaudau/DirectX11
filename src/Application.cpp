#include "Application.h"
#include "base/Input.h"

// Events
#include "event/ApplicationEvent.h"
#include "event/KeyEvent.h"
#include "event/MouseEvent.h"

// Systems
#include "scene/ViewportRenderer.h"
#include "asset/AssetManager.h"

namespace Core
{

Application* Application::s_instance = nullptr;

Application::Application(const std::string &name)
{
    if (s_instance) {
        CORE_ERROR("Application already exists!");
    }
    s_instance = this;

    if (!Init(name)) {
        CORE_FATAL("Failed to initialize Application!");
        m_isRunning = false;
    }
}

Application::~Application()
{
    Shutdown();
    s_instance = nullptr;
}

bool Application::Init(const std::string &name)
{
    Core::Log::Init();

    // 1. Init Window (GLFW)
    if (!glfwInit())
    {
        CORE_FATAL("GLFW: Unable to initialize");
        return false;
    }
    
    GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* videoMode = glfwGetVideoMode(primaryMonitor);
    int width = static_cast<int32_t>(videoMode->width * 0.9f);
    int height = static_cast<int32_t>(videoMode->height * 0.9f);
    
    glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_FALSE);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); // Disable OpenGL context creation
    
    m_window = glfwCreateWindow(width, height, name.c_str(), nullptr, nullptr);
    if (m_window == nullptr)
    {
        CORE_FATAL("GLFW: Unable to create window");
        glfwTerminate();
        return false;
    }
    
    // Center Window
    const int32_t windowLeft = videoMode->width / 2 - width / 2;
    const int32_t windowTop = videoMode->height / 2 - height / 2;
    glfwSetWindowPos(m_window, windowLeft, windowTop);
    
    GLFWCallbackSetup();
    Input::Init(m_window);

    // 2. Init Driver (Direct3D)
    m_direct3D = std::make_unique<Core::Direct3D>();
    HWND hwnd = glfwGetWin32Window(m_window);
    if (!m_direct3D->Init(hwnd, width, height)) {
        CORE_FATAL("D3D11: Unable to initialize");
        return false;
    }

    // 3. Init Assets & Backend Renderer
    AssetManager::Init(m_direct3D.get());
    m_renderer = std::make_unique<Core::Renderer>(m_direct3D.get());    

    // 4. Init Frontend System (ViewportRenderer)
    ViewportRenderer::Init(m_renderer.get());

    // 5. Init Data Container (Scene)
    m_scene = std::make_unique<Core::Scene>();

    // 6. Init Global Layers (ImGui)
    std::unique_ptr<ImGuiLayer> imguiLayer = std::make_unique<ImGuiLayer>(m_window, m_direct3D.get());
    m_imGuiLayer = imguiLayer.get();
    PushOverlay(std::move(imguiLayer));

    CORE_INFO("Engine initialized successfully!");
    return true;
}

void Application::Run()
{
    m_lastFrameTime = (float)glfwGetTime();

    while (!glfwWindowShouldClose(m_window) && m_isRunning)
    {
        glfwPollEvents();

        float currentTime = (float)glfwGetTime();
        float dt = currentTime - m_lastFrameTime;
        m_lastFrameTime = currentTime;
        
        // --- UPDATE PHASE ---
        this->OnUpdate(dt);
        for (const auto& layer : m_layerStack) {
            layer->OnUpdate(dt);
        }
        if (m_scene->IsRunning())
        {
            m_scene->OnUpdateRuntime(dt);
        } else
        {
            m_scene->OnUpdate(dt);
        }

        // --- SCENE RENDER PHASE ---
        for (const auto& view : m_renderViews)
        {
            if (view.TargetBuffer)
            {
                // Bind FBO -> Clear -> Vẽ Scene -> Unbind
                ViewportRenderer::BindFrameBuffer(view.TargetBuffer);
                ViewportRenderer::BeginScene(view.Camera, view.Lights);
                ViewportRenderer::SubmitScene(m_scene.get());
                ViewportRenderer::EndScene();
                ViewportRenderer::UnbindFrameBuffer();
            }
        }
        ClearRenderViews();

        // --- COMPOSITE / UI PHASE ---
        float clearColor[] = { 0.0f, 0.0f, 0.0f, 1.0f }; // Bị ImGui Dockspace đè rồi
        m_renderer->BeginFrame(clearColor);
        
        m_imGuiLayer->Begin();
        for (const auto& layer : m_layerStack) {
            layer->OnImGuiRender();
        }
        m_imGuiLayer->End();
        
        m_renderer->EndFrame(true); // VSync = true
    }
}

void Application::Shutdown()
{
    // Hủy theo thứ tự ngược lại lúc tạo để tránh crash dependency
    m_scene.reset();
    
    // Shutdown System
    AssetManager::Shutdown();
    
    // Shutdown Backend
    m_renderer.reset();
    m_direct3D->Terminate();
    
    glfwDestroyWindow(m_window);
    glfwTerminate();
}

void Application::OnEvent(Event &e)
{
    EventDispatcher dispatcher(e);

    // Xử lý các sự kiện hệ thống cốt lõi
    dispatcher.Dispatch<WindowCloseEvent>([this](WindowCloseEvent& e) {
        return OnWindowClose(e);
    });
    
    dispatcher.Dispatch<WindowResizeEvent>([this](WindowResizeEvent& e) {
        return OnWindowResize(e);
    });

    // Truyền sự kiện xuống LayerStack (từ Overlay xuống Layer thường)
    for (auto it = m_layerStack.rbegin(); it != m_layerStack.rend(); ++it)
    {
        if (e.handled) break;
        (*it)->OnEvent(e);
    }
}

void Application::PushLayer(std::unique_ptr<Layer>&& layer) 
{ 
    m_layerStack.PushLayer(std::move(layer)); 
}

void Application::PushOverlay(std::unique_ptr<Layer>&& overlay) 
{ 
    m_layerStack.PushOverlay(std::move(overlay)); 
}

std::pair<int, int> Application::GetWindowPos()
{
    int xpos, ypos;
    glfwGetWindowPos(m_window, &xpos, &ypos);
    return std::pair(xpos, ypos);
}

std::pair<int, int> Application::GetWindowSize()
{
    int width, height;
    glfwGetWindowSize(m_window, &width, &height);
    return std::pair(width, height);
}

bool Application::OnWindowClose([[maybe_unused]] WindowCloseEvent &e)
{
    m_isRunning = false;
    return true;
}

bool Application::OnWindowResize(WindowResizeEvent &e)
{
    if (e.GetWidth() == 0 || e.GetHeight() == 0) return false;

    m_direct3D->ResizeBackBuffer(e.GetWidth(), e.GetHeight());
    
    return true;
}

void Application::GLFWCallbackSetup()
{
    glfwSetWindowUserPointer(m_window, this);

    // --- KEYBOARD ---
    glfwSetKeyCallback(m_window, [](GLFWwindow* window, int key, int scancode, int action, int mods)
    {
        Application& app = *(Application*)glfwGetWindowUserPointer(window);
        switch (action)
        {
            case GLFW_PRESS: {
                KeyPressedEvent event(key, mods, 0);
                app.OnEvent(event);
                break;
            }
            case GLFW_RELEASE: {
                KeyReleasedEvent event(key, mods);
                app.OnEvent(event);
                break;
            }
            case GLFW_REPEAT: {
                KeyPressedEvent event(key, mods, 1);
                app.OnEvent(event);
                break;
            }
        }
    });

    // --- MOUSE BUTTON ---
    glfwSetMouseButtonCallback(m_window, [](GLFWwindow* window, int button, int action, int mods)
    {
        Application& app = *(Application*)glfwGetWindowUserPointer(window);
        switch (action)
        {
            case GLFW_PRESS: {
                MouseButtonPressedEvent event(button, mods);
                app.OnEvent(event);
                break;
            }
            case GLFW_RELEASE: {
                MouseButtonReleasedEvent event(button, mods);
                app.OnEvent(event);
                break;
            }
        }
    });

    // --- MOUSE MOVE ---
    glfwSetCursorPosCallback(m_window, [](GLFWwindow* window, double xPos, double yPos)
    {
        Application& app = *(Application*)glfwGetWindowUserPointer(window);
        MouseMovedEvent event((float)xPos, (float)yPos);
        app.OnEvent(event);
    });

    // --- SCROLL ---
    glfwSetScrollCallback(m_window, [](GLFWwindow* window, double xOffset, double yOffset)
    {
        Application& app = *(Application*)glfwGetWindowUserPointer(window);
        MouseScrolledEvent event((float)xOffset, (float)yOffset);
        app.OnEvent(event);
    });

    // --- RESIZE ---
    glfwSetFramebufferSizeCallback(m_window, [](GLFWwindow* window, int width, int height)
    {
        Application& app = *(Application*)glfwGetWindowUserPointer(window);
        WindowResizeEvent event(width, height);
        app.OnEvent(event);
    });
}

} // namespace Core