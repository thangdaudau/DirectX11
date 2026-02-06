#pragma once

#include "event/Event.h"

namespace Core
{

class Layer
{
public:
    Layer(const std::string& name = "Layer") : m_debugName(name) {};
    virtual ~Layer() {};

    virtual void OnAttach() {}
    virtual void OnDetach() {}
    virtual void OnUpdate(float dt) {}
    virtual void OnImGuiRender() {} // Dành riêng cho ImGui
    virtual void OnEvent(Event& event) {}

    const std::string& GetName() const { return m_debugName; }
protected:
    std::string m_debugName;
};

} // namespace Core