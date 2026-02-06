#pragma once

#include <GLFW/glfw3.h>
#include "KeyCodes.h"
#include "MouseCodes.h"

namespace Core {

class Input {
public:
    static GLFWwindow* s_nativeWindow;
    
    static void Init(GLFWwindow* nativeWindow);
    static bool IsKeyPressed(Key key);
    static bool IsMouseButtonPressed(Mouse button);
    
    static std::pair<float, float> GetMousePosition();
    static float GetMouseX();
    static float GetMouseY();
};

}