#pragma once

#define GLFW_INCLUDE_NONE

#include <GLFW/glfw3.h>

#include "bc/experimental/attributes.hpp"
#include "bc/core/types.hpp"

namespace bc::engine::platform
{
    class input : public experimental::non_copyable
    {
    public:
        friend class platform;

        enum class flag : uint32
        {
            none = 0
            //decorated = binary::bit_mask<uint32>(0),
        };

        struct create_info
        {
            flag flags;
        };

        enum class key : int
        {
            one = GLFW_KEY_1,
            two = GLFW_KEY_2,
            three = GLFW_KEY_3,
            four = GLFW_KEY_4,
            five = GLFW_KEY_5,
            six = GLFW_KEY_6,
            seven = GLFW_KEY_7,
            eight = GLFW_KEY_8,
            nine = GLFW_KEY_9,
            zero = GLFW_KEY_0,

            q = GLFW_KEY_Q,
            w = GLFW_KEY_W,
            e = GLFW_KEY_E,
            r = GLFW_KEY_R,
            t = GLFW_KEY_T,
            y = GLFW_KEY_Y,
            u = GLFW_KEY_U,
            i = GLFW_KEY_I,
            o = GLFW_KEY_O,
            p = GLFW_KEY_P,

            a = GLFW_KEY_A,
            s = GLFW_KEY_S,
            d = GLFW_KEY_D,
            f = GLFW_KEY_F,
            g = GLFW_KEY_G,
            h = GLFW_KEY_H,
            j = GLFW_KEY_J,
            k = GLFW_KEY_K,
            l = GLFW_KEY_L,

            z = GLFW_KEY_Z,
            x = GLFW_KEY_X,
            c = GLFW_KEY_C,
            v = GLFW_KEY_V,
            b = GLFW_KEY_B,
            n = GLFW_KEY_N,
            m = GLFW_KEY_M,

            grave_accent = GLFW_KEY_GRAVE_ACCENT,
            minus = GLFW_KEY_MINUS,
            equal = GLFW_KEY_EQUAL,
            left_bracket = GLFW_KEY_LEFT_BRACKET,
            right_bracket = GLFW_KEY_RIGHT_BRACKET,
            semicolon = GLFW_KEY_SEMICOLON,
            apostrophe = GLFW_KEY_APOSTROPHE,
            backslash = GLFW_KEY_BACKSLASH,
            comma = GLFW_KEY_COMMA,
            period = GLFW_KEY_PERIOD,
            slash = GLFW_KEY_SLASH,

            space = GLFW_KEY_SPACE,
            up = GLFW_KEY_UP,
            left = GLFW_KEY_LEFT,
            down = GLFW_KEY_DOWN,
            right = GLFW_KEY_RIGHT,

            escape = GLFW_KEY_ESCAPE,
            tab = GLFW_KEY_TAB,
            caps_lock = GLFW_KEY_CAPS_LOCK,
            left_shift = GLFW_KEY_LEFT_SHIFT,
            left_alt = GLFW_KEY_LEFT_ALT,
            left_control = GLFW_KEY_LEFT_CONTROL,

            backspace = GLFW_KEY_BACKSPACE,
            enter = GLFW_KEY_ENTER,
            right_shift = GLFW_KEY_RIGHT_SHIFT,
            right_alt = GLFW_KEY_RIGHT_ALT,
            right_control = GLFW_KEY_RIGHT_CONTROL,

            unknown = GLFW_KEY_UNKNOWN,
        };

        // ---

        

    private:
        constexpr explicit input(GLFWwindow* handle) :
            handle_{handle}
        {
        }

        Void key_callback(GLFWwindow* window, int key, int, int action, int)
        {
            if(action == GLFW_REPEAT)
                return;

            if(key < 0 || key > GLFW_KEY_LAST)
                return;

            input* current{static_cast<input*>(glfwGetWindowUserPointer(window))};
            //current
        }

        Void mouse_callback(GLFWwindow* window, float64 x, float64 y)
        {

        }

        GLFWwindow* handle_;
    };
}