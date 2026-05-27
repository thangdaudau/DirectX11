#pragma once

#include <spdlog/fmt/ostr.h>

namespace Core
{

enum class EventType
{
    None = 0,
    WindowClose, WindowResize, WindowFocus, WindowLostFocus,
    KeyPressed, KeyReleased, KeyTyped,
    MouseButtonPressed, MouseButtonReleased, MouseMoved, MouseScrolled
};

enum EventCategory
{
    None = 0,
    EventCategoryApplication    = 1 << 0,
    EventCategoryInput          = 1 << 1,
    EventCategoryKeyboard       = 1 << 2,
    EventCategoryMouse          = 1 << 3,
    EventCategoryMouseButton    = 1 << 4
};

#define EVENT_CLASS_TYPE(type) static EventType GetStaticType() { return EventType::type; }\
                               virtual EventType GetEventType() const override { return GetStaticType(); }\
                               virtual const char* GetName() const override { return #type; }

#define EVENT_CLASS_CATEGORY(category) virtual int GetCategoryFlags() const override { return category; }



class Event
{
public:
    virtual ~Event() = default;

    bool handled = false; // Đánh dấu sự kiện đã được xử lý chưa

    virtual EventType GetEventType() const = 0;
    virtual const char* GetName() const = 0;
    virtual int GetCategoryFlags() const = 0;
    virtual std::string ToString() const { return GetName(); }

    bool IsInCategory(EventCategory category)
    {
        return GetCategoryFlags() & category;
    }
};



class EventDispatcher
{
public:
    EventDispatcher(Event& event) : m_event(event) {}

    // F sẽ là hàm xử lý, vd: bool OnWindowResize(WindowResizeEvent& e)
    template<typename T, typename F>
    bool Dispatch(const F& func)
    {
        if (m_event.GetEventType() == T::GetStaticType())
        {
            // Ép kiểu sự kiện về đúng loại T và gọi hàm
            m_event.handled |= func(static_cast<T&>(m_event));
            return true;
        }
        return false;
    }
private:
    Event& m_event;
};

inline std::ostream& operator<<(std::ostream& os, const Event& e)
{
    return os << e.ToString();
}
} // namespace Core



// Định nghĩa format cho spdlog để in được Event object
template <> struct fmt::formatter<Core::Event> : fmt::ostream_formatter {};
