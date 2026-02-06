#pragma once

#include "Layer.h"

namespace Core
{

class ImGuiLayer : public Layer
{
public:
    ImGuiLayer();
    ~ImGuiLayer();

    virtual void OnAttach() override;
    virtual void OnDetach() override;
    // Chúng ta không dùng OnUpdate cho ImGui, chỉ dùng render
    virtual void OnImGuiRender() override; 
    virtual void OnEvent(Event& e) override;

    // Hai hàm này để bắt đầu và kết thúc frame vẽ UI
    void Begin();
    void End();

private:
    // float m_Time = 0.0f;
};

} // namespace Core