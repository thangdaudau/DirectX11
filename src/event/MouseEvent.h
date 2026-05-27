#pragma once

#include "Event.h"
#include "input/Mods.h"
#include "input/MouseCodes.h"

namespace Core {

class MouseMovedEvent : public Event
{
public:
    MouseMovedEvent(float x, float y) : m_mouseX(x), m_mouseY(y) {}

    float GetX() const { return m_mouseX; }
    float GetY() const { return m_mouseY; }

    std::string ToString() const override
    {
        std::stringstream ss;
        ss << "MouseMovedEvent: " << m_mouseX << ", " << m_mouseY;
        return ss.str();
    }

    EVENT_CLASS_TYPE(MouseMoved)
    EVENT_CLASS_CATEGORY(EventCategoryInput | EventCategoryMouse)
private:
    float m_mouseX, m_mouseY;
};



class MouseButtonEvent : public Event
{
public:
    Mouse GetMouseButton() const { return m_button; }
    Mods GetMods() const { return m_mods; }

    EVENT_CLASS_CATEGORY(EventCategoryInput | EventCategoryMouse | EventCategoryMouseButton)
protected:
    MouseButtonEvent(int button, int mods) : m_button(static_cast<Mouse>(button)), m_mods(static_cast<Mods>(mods)) {}
    Mouse m_button;
    Mods m_mods;
};



class MouseButtonPressedEvent : public MouseButtonEvent
{
public:
    MouseButtonPressedEvent(int button, int mods) : MouseButtonEvent(button, mods) {}

    std::string ToString() const override
    {
        std::stringstream ss;
        ss << "MouseButtonPressedEvent: " << m_button << ", " << m_mods;
        return ss.str();
    }

    EVENT_CLASS_TYPE(MouseButtonPressed)
};


class MouseButtonReleasedEvent : public MouseButtonEvent
{
public:
    MouseButtonReleasedEvent(int button, int mods) : MouseButtonEvent(button, mods) {}

    std::string ToString() const override
    {
        std::stringstream ss;
        ss << "MouseButtonReleasedEvent: " << m_button << ", " << m_mods;
        return ss.str();
    }

    EVENT_CLASS_TYPE(MouseButtonReleased)
};



class MouseScrolledEvent : public Event
{
public:
    MouseScrolledEvent(float xOffset, float yOffset)
        : m_xOffset(xOffset), m_yOffset(yOffset) {}

    float GetXOffset() const { return m_xOffset; }
    float GetYOffset() const { return m_yOffset; }

    std::string ToString() const override
    {
        std::stringstream ss;
        ss << "MouseScrolledEvent: " << m_xOffset << ", " << m_yOffset;
        return ss.str();
    }

    EVENT_CLASS_TYPE(MouseScrolled)
    EVENT_CLASS_CATEGORY(EventCategoryMouse | EventCategoryInput)
private:
    float m_xOffset, m_yOffset;
};

} // namespace Core