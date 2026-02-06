#include "Input.h"

namespace Core {

GLFWwindow* Input::s_nativeWindow = nullptr;

void Input::Init(GLFWwindow *nativeWindow)
{
    s_nativeWindow = nativeWindow;
}

bool Input::IsKeyPressed(Key key)
{
    // Ép kiểu Key về int của GLFW
    auto state = glfwGetKey(s_nativeWindow, static_cast<int32_t>(key));
    return state == GLFW_PRESS || state == GLFW_REPEAT;
}

bool Input::IsMouseButtonPressed(Mouse button)
{
    auto state = glfwGetMouseButton(s_nativeWindow, static_cast<int32_t>(button));
    return state == GLFW_PRESS;
}

std::pair<float, float> Input::GetMousePosition()
{
    double xpos, ypos;
    glfwGetCursorPos(s_nativeWindow, &xpos, &ypos);
    return { (float)xpos, (float)ypos };
}

float Input::GetMouseX()
{
    return GetMousePosition().first;
}

float Input::GetMouseY()
{
    return GetMousePosition().second;
}

}