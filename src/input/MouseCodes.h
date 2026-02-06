#pragma once

#include <GLFW/glfw3.h>

namespace Core {

enum class Mouse
{
    Button1         = GLFW_MOUSE_BUTTON_1,
    Button2         = GLFW_MOUSE_BUTTON_2,
    Button3         = GLFW_MOUSE_BUTTON_3,
    Button4         = GLFW_MOUSE_BUTTON_4,
    Button5         = GLFW_MOUSE_BUTTON_5,
    Button6         = GLFW_MOUSE_BUTTON_6,
    Button7         = GLFW_MOUSE_BUTTON_7,
    Button8         = GLFW_MOUSE_BUTTON_8,

    ButtonLast      = GLFW_MOUSE_BUTTON_LAST,
    ButtonLeft      = GLFW_MOUSE_BUTTON_LEFT,
    ButtonRight     = GLFW_MOUSE_BUTTON_RIGHT,
    ButtonMiddle    = GLFW_MOUSE_BUTTON_MIDDLE
};

inline std::ostream& operator<<(std::ostream& os, Mouse code)
{
    return os << static_cast<int>(code);
}

} // namespace 
