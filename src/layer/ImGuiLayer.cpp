#include "ImGuiLayer.h"

#include "event/ApplicationEvent.h"
#include "event/KeyEvent.h"
#include "event/MouseEvent.h"

namespace Core {

ImGuiLayer::ImGuiLayer(GLFWwindow* nativeWindow, Direct3D* direct3D) 
    : Layer("ImGuiLayer"), m_nativeWindow(nativeWindow), m_direct3D(direct3D) {}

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
    style.PopupRounding = 5.0f;
    style.PopupBorderSize = 2.0f;
    style.FontSizeBase = 20.0f;
    // --- BẮT ĐẦU CHỈNH MÀU CHO NGẦU ---
    auto& colors = ImGui::GetStyle().Colors;

    // Title Bar (Thanh tiêu đề cửa sổ): Đen tuyền
    colors[ImGuiCol_TitleBg]          = ImVec4{ 0.0f, 0.0f, 0.0f, 1.0f };
    colors[ImGuiCol_TitleBgActive]    = ImVec4{ 0.15f, 0.15f, 0.15f, 1.0f }; // Khi click vào thì sáng lên chút xíu
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4{ 0.0f, 0.0f, 0.0f, 1.0f };

    // Tab (Cái tab khi Docking): Cũng đen luôn cho liền mạch
    colors[ImGuiCol_Tab]                = ImVec4{ 0.0f, 0.0f, 0.0f, 1.0f };
    colors[ImGuiCol_TabHovered]         = ImVec4{ 0.3f, 0.3f, 0.3f, 1.0f };
    colors[ImGuiCol_TabActive]          = ImVec4{ 0.15f, 0.15f, 0.15f, 1.0f }; // Tab đang chọn
    colors[ImGuiCol_TabUnfocused]       = ImVec4{ 0.0f, 0.0f, 0.0f, 1.0f };
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4{ 0.15f, 0.15f, 0.15f, 1.0f };

    // Header (Mấy cái dòng trong list, menu): Xám đậm
    colors[ImGuiCol_Header]        = ImVec4{ 0.2f, 0.2f, 0.2f, 1.0f };
    colors[ImGuiCol_HeaderHovered] = ImVec4{ 0.3f, 0.3f, 0.3f, 1.0f };
    colors[ImGuiCol_HeaderActive]  = ImVec4{ 0.15f, 0.15f, 0.15f, 1.0f };

    // Window Bg (Nền cửa sổ): Cho tối hơn mặc định một tí
    colors[ImGuiCol_WindowBg] = ImVec4{ 0.1f, 0.1f, 0.1f, 1.0f };

    // Màu border cho mọi thứ
    colors[ImGuiCol_Border]         = ImVec4{ 0.15f, 0.15f, 0.15f, 1.0f };

    // Màu của checkbox, radio button (cái danh sách chọn chọn), plot, slider, text input
    colors[ImGuiCol_FrameBg]        = ImVec4{ 0.2f, 0.2f, 0.2f, 1.0f };
    colors[ImGuiCol_FrameBgHovered] = ImVec4{ 0.3f, 0.3f, 0.3f, 1.0f };
    colors[ImGuiCol_FrameBgActive]  = ImVec4{ 0.15f, 0.15f, 0.15f, 1.0f };

    // Màu của of popups, menus, tooltips windows (cái popup hiện ra khi di chuột vào frame)
    colors[ImGuiCol_PopupBg]        = ImVec4{ 0.15f, 0.15f, 0.15f, 1.0f };




    // Nếu mò vào đây sẽ thấy imgui lưu callbacks của user, nên không cần lo user's callbacks bị ghi đè
    // Luồng callback: user -> imgui
    ImGui_ImplGlfw_InitForOther(m_nativeWindow, true);
    ImGui_ImplDX11_Init(m_direct3D->GetDevice(), m_direct3D->GetContext());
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
    // if (show)
    //     ImGui::ShowDemoWindow(&show);
}

void ImGuiLayer::OnEvent(Event &e)
{
    // TODO: chặn sự kiện, nhưng chưa biết làm
}

void ImGuiLayer::Begin()
{
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGuizmo::BeginFrame();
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

    ImGui::Begin("MainDockSpace", nullptr, window_flags);
    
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
    
    int width, height;
    glfwGetWindowSize(m_nativeWindow, &width, &height);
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