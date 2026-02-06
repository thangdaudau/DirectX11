#include "ImGuiLayer.h"

#include "Application.h"
#include "event/ApplicationEvent.h"
#include "event/KeyEvent.h"
#include "event/MouseEvent.h"

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_dx11.h>

#include <GLFW/glfw3.h>

namespace Core {

ImGuiLayer::ImGuiLayer() : Layer("ImGuiLayer") {}

ImGuiLayer::~ImGuiLayer() {}

void ImGuiLayer::OnAttach()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Cho phép dùng phím điều hướng
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;     // <--- QUAN TRỌNG: Kéo thả cửa sổ
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;   // Cho phép kéo cửa sổ ra khỏi màn hình chính

    
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        style.WindowRounding = 0.0f;
    }
    style.FontSizeBase = 20;
    // --- BẮT ĐẦU CHỈNH MÀU CHO NGẦU ---
    auto& colors = ImGui::GetStyle().Colors;

    // 1. Title Bar (Thanh tiêu đề cửa sổ): Đen tuyền
    colors[ImGuiCol_TitleBg]          = ImVec4{ 0.0f, 0.0f, 0.0f, 1.0f };
    colors[ImGuiCol_TitleBgActive]    = ImVec4{ 0.15f, 0.15f, 0.15f, 1.0f }; // Khi click vào thì sáng lên chút xíu
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4{ 0.0f, 0.0f, 0.0f, 1.0f };

    // 2. Tab (Cái tab khi Docking): Cũng đen luôn cho liền mạch
    colors[ImGuiCol_Tab]                = ImVec4{ 0.0f, 0.0f, 0.0f, 1.0f };
    colors[ImGuiCol_TabHovered]         = ImVec4{ 0.3f, 0.3f, 0.3f, 1.0f };
    colors[ImGuiCol_TabActive]          = ImVec4{ 0.15f, 0.15f, 0.15f, 1.0f }; // Tab đang chọn
    colors[ImGuiCol_TabUnfocused]       = ImVec4{ 0.0f, 0.0f, 0.0f, 1.0f };
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4{ 0.15f, 0.15f, 0.15f, 1.0f };

    // 3. Header (Mấy cái dòng trong list, menu): Xám đậm
    colors[ImGuiCol_Header]        = ImVec4{ 0.2f, 0.2f, 0.2f, 1.0f };
    colors[ImGuiCol_HeaderHovered] = ImVec4{ 0.3f, 0.3f, 0.3f, 1.0f };
    colors[ImGuiCol_HeaderActive]  = ImVec4{ 0.15f, 0.15f, 0.15f, 1.0f };

    // 4. Window Bg (Nền cửa sổ): Cho tối hơn mặc định một tí
    colors[ImGuiCol_WindowBg] = ImVec4{ 0.1f, 0.1f, 0.1f, 1.0f };


    Application& app = Application::Get();
    GLFWwindow* window = static_cast<GLFWwindow*>(app.GetNativeWindow());
    
    auto d3d = app.GetDirect3D();

    ImGui_ImplGlfw_InitForOther(window, false);
    ImGui_ImplDX11_Init(d3d->GetDevice(), d3d->GetContext());
}

void ImGuiLayer::OnDetach()
{
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void ImGuiLayer::OnImGuiRender()
{
    // Hàm này để render demo window test thử
    // static bool show = true;
    // ImGui::ShowDemoWindow(&show);
}

void ImGuiLayer::OnEvent(Event &e)
{
    EventDispatcher dispatcher(e);
    GLFWwindow* window = static_cast<GLFWwindow*>(Application::Get().GetNativeWindow());

    dispatcher.Dispatch<MouseButtonPressedEvent>([window](MouseButtonPressedEvent& e) {
        ImGui_ImplGlfw_MouseButtonCallback(window, e.GetMouseButton(), GLFW_PRESS, e.GetMods());
        return false; // Chưa chặn vội, để xử lý logic chặn ở cuối hàm
    });

    dispatcher.Dispatch<MouseButtonReleasedEvent>([window](MouseButtonReleasedEvent& e) {
        ImGui_ImplGlfw_MouseButtonCallback(window, e.GetMouseButton(), GLFW_RELEASE, e.GetMods());
        return false;
    });

    dispatcher.Dispatch<MouseMovedEvent>([window](MouseMovedEvent& e) {
        ImGui_ImplGlfw_CursorPosCallback(window, e.GetX(), e.GetY());
        return false;
    });

    dispatcher.Dispatch<MouseScrolledEvent>([window](MouseScrolledEvent& e) {
        ImGui_ImplGlfw_ScrollCallback(window, e.GetXOffset(), e.GetYOffset());
        return false;
    });

    dispatcher.Dispatch<KeyPressedEvent>([window](KeyPressedEvent& e) {
        ImGui_ImplGlfw_KeyCallback(window, e.GetKeyCode(), 0, GLFW_PRESS, e.GetMods());
        
        // ImGui cần Char callback để gõ văn bản (tiếng Việt/Unicode...)
        // Nhưng tạm thời cứ map phím cơ bản đã
        ImGui_ImplGlfw_CharCallback(window, (unsigned int)e.GetKeyCode()); 
        return false;
    });

    dispatcher.Dispatch<KeyReleasedEvent>([window](KeyReleasedEvent& e) {
        ImGui_ImplGlfw_KeyCallback(window, e.GetKeyCode(), 0, GLFW_RELEASE, e.GetMods());
        return false;
    });
    
    dispatcher.Dispatch<WindowResizeEvent>([](WindowResizeEvent& e) {
        ImGuiIO& io = ImGui::GetIO();
        io.DisplaySize = ImVec2((float)e.GetWidth(), (float)e.GetHeight());
        io.DisplayFramebufferScale = ImVec2(1.0f, 1.0f);
        // ImGui backend thường tự lo resize, nhưng set tay cho chắc nếu cần
        return false;
    });

    // --- LOGIC CHẶN SỰ KIỆN (BLOCKING) ---
    // Đây là chỗ trả lời câu hỏi "e.handled để làm cái đ*o gì" của ông:
    // Nếu ImGuiLayer nằm trên cùng (Overlay), nó nhận event trước.
    // Nếu nó set e.Handled = true, vòng lặp trong Application sẽ break,
    // layer bên dưới (Game) sẽ không nhận được event nữa.
    
    ImGuiIO& io = ImGui::GetIO();
    
    // Nếu chuột đang lảng vảng trên cửa sổ UI -> Game không được quay Camera
    if (e.IsInCategory(EventCategoryMouse) && io.WantCaptureMouse)
    {
        e.handled = true;
    }
    
    // Nếu đang gõ text trong UI -> Game không được nhận phím di chuyển
    if (e.IsInCategory(EventCategoryKeyboard) && io.WantCaptureKeyboard)
    {
        e.handled = true;
    }
}

void ImGuiLayer::Begin()
{
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGuiViewport* viewport = ImGui::GetMainViewport();

    // Set vị trí và kích thước cửa sổ DockSpace trùng khít với Viewport
    ImGui::SetNextWindowPos(viewport->Pos);
    ImGui::SetNextWindowSize(viewport->Size);
    ImGui::SetNextWindowViewport(viewport->ID);

    // Style: Không bo góc, không viền
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    
    // Flag: Không cho di chuyển, không cho resize, không title bar, không collapse...
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDocking;
    window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
    window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

    // Quan trọng: Bỏ padding để dock sát lề
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

    ImGui::Begin("DockSpace Demo", nullptr, window_flags);
    
    ImGui::PopStyleVar(); // Pop WindowPadding
    ImGui::PopStyleVar(2); // Pop Rounding và BorderSize

    // Kích hoạt DockSpace ID
    ImGuiIO& io = ImGui::GetIO();
    if (io.ConfigFlags & ImGuiConfigFlags_DockingEnable)
    {
        ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
        ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);
    }
}

void ImGuiLayer::End()
{
    ImGui::End();

    ImGuiIO& io = ImGui::GetIO();
    Application& app = Application::Get();
    
    int width, height;
    glfwGetWindowSize(static_cast<GLFWwindow*>(app.GetNativeWindow()), &width, &height);
    io.DisplaySize = ImVec2((float)width, (float)height);

    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        GLFWwindow* backup_current_context = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_current_context);
    }
}

} // namespace Core