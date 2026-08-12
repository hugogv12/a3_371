#pragma once

#include <GLFW/glfw3.h>

// Assignment 3 says to use the SAME keyboard keys used in Assignment 2.
//
// These bindings now follow the Assignment 2 repository supplied by the user:
//
//   W / S      -> translate up / down
//   A / D      -> translate left / right
//   Q / E      -> rotate around Z
//   R / F      -> scale bigger / smaller
//   Space      -> reset
//   Escape     -> quit
//
// Assignment 3 is a 3D OBJ project, so the extra Z-translation and X/Y rotation
// controls below use additional keys without changing the Assignment 2 keys.

namespace InputBindings
{
    // Assignment 2 translation keys
    constexpr int TranslateLeft  = GLFW_KEY_A;
    constexpr int TranslateRight = GLFW_KEY_D;
    constexpr int TranslateUp    = GLFW_KEY_W;
    constexpr int TranslateDown  = GLFW_KEY_S;

    // Extra Assignment 3 depth translation
    constexpr int TranslateForward  = GLFW_KEY_PAGE_UP;
    constexpr int TranslateBackward = GLFW_KEY_PAGE_DOWN;

    // Extra Assignment 3 X/Y rotations
    constexpr int RotateXPositive = GLFW_KEY_UP;
    constexpr int RotateXNegative = GLFW_KEY_DOWN;
    constexpr int RotateYPositive = GLFW_KEY_RIGHT;
    constexpr int RotateYNegative = GLFW_KEY_LEFT;

    // Assignment 2 rotation keys
    constexpr int RotateZPositive = GLFW_KEY_Q;
    constexpr int RotateZNegative = GLFW_KEY_E;

    // Assignment 2 scaling keys
    constexpr int ScaleUp   = GLFW_KEY_R;
    constexpr int ScaleDown = GLFW_KEY_F;

    // Assignment 2 utility keys
    constexpr int Reset = GLFW_KEY_SPACE;
    constexpr int Exit  = GLFW_KEY_ESCAPE;
}
