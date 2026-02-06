#pragma once

#include "Event.h"

namespace Core
{

class KeyEvent : public Event
{
public:
    int GetKeyCode() const { return m_keyCode; }
    int GetMods() const { return m_mods; }

    EVENT_CLASS_CATEGORY(EventCategoryInput | EventCategoryKeyboard)

protected:
    KeyEvent(int keycode, int mods) : m_keyCode(keycode), m_mods(mods) {}
    int m_keyCode;
    int m_mods;
};



class KeyPressedEvent : public KeyEvent
{
public:
    KeyPressedEvent(int keycode, int mods, bool isRepeat = false)
        : KeyEvent(keycode, mods), m_isRepeat(isRepeat) {}

    bool IsRepeat() const { return m_isRepeat; }

    std::string ToString() const override
    {
        std::stringstream ss;
        ss << "KeyPressedEvent: " << m_keyCode << ", " << m_mods <<  " (repeat = " << m_isRepeat << ")";
        return ss.str();
    }

    EVENT_CLASS_TYPE(KeyPressed)

private:
    bool m_isRepeat;
};



class KeyReleasedEvent : public KeyEvent
{
public:
    KeyReleasedEvent(int keycode, int mods) : KeyEvent(keycode, mods) {}

    std::string ToString() const override
    {
        std::stringstream ss;
        ss << "KeyReleasedEvent: " << m_keyCode << ", " << m_mods;
        return ss.str();
    }

    EVENT_CLASS_TYPE(KeyReleased)
};

} // namespace Core
