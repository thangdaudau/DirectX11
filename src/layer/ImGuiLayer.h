#pragma once

#include "Layer.h"
#include "render/Direct3D.h"

namespace Core
{

class ImGuiLayer : public Layer
{
public:
    ImGuiLayer(GLFWwindow* nativeWindow, Direct3D* direct3D);
    ~ImGuiLayer();

    virtual void OnAttach() override;
    virtual void OnDetach() override;
    virtual void OnImGuiRender() override; 
    virtual void OnEvent(Event& e) override;

    // Hai hàm này để bắt đầu và kết thúc frame vẽ UI
    void Begin();
    void End();

private:
    // float m_Time = 0.0f;
    GLFWwindow* m_nativeWindow;
    Direct3D* m_direct3D;
};

} // namespace Core