#pragma once

#include <GLFW/glfw3.h>
#include <utility>

#include "bc/binary/flagwise.hpp"
#include "bc/core/attributes.hpp"
#include "bc/core/types.hpp"
#include "bc/container/array.hpp"
#include "bc/math/vector.hpp"

namespace bc::engine::platform
{
    class Input : public NonCopyable
    {
    public:
        friend class Platform;

        enum class CursorMode : int
        {
            NORMAL = GLFW_CURSOR_NORMAL,
            DISABLED = GLFW_CURSOR_DISABLED,
            HIDDEN = GLFW_CURSOR_HIDDEN,
            CAPTURED = GLFW_CURSOR_CAPTURED,
        };

        struct CreateInfo
        {
            CursorMode cursorMode;
        };

        enum class Key : int
        {
            ONE = GLFW_KEY_1,
            TWO = GLFW_KEY_2,
            THREE = GLFW_KEY_3,
            FOUR = GLFW_KEY_4,
            FIVE = GLFW_KEY_5,
            SIX = GLFW_KEY_6,
            SEVEN = GLFW_KEY_7,
            EIGHT = GLFW_KEY_8,
            NINE = GLFW_KEY_9,
            ZERO = GLFW_KEY_0,

            Q = GLFW_KEY_Q,
            W = GLFW_KEY_W,
            E = GLFW_KEY_E,
            R = GLFW_KEY_R,
            T = GLFW_KEY_T,
            Y = GLFW_KEY_Y,
            U = GLFW_KEY_U,
            I = GLFW_KEY_I,
            O = GLFW_KEY_O,
            P = GLFW_KEY_P,

            A = GLFW_KEY_A,
            S = GLFW_KEY_S,
            D = GLFW_KEY_D,
            F = GLFW_KEY_F,
            G = GLFW_KEY_G,
            H = GLFW_KEY_H,
            J = GLFW_KEY_J,
            K = GLFW_KEY_K,
            L = GLFW_KEY_L,

            Z = GLFW_KEY_Z,
            X = GLFW_KEY_X,
            C = GLFW_KEY_C,
            V = GLFW_KEY_V,
            B = GLFW_KEY_B,
            N = GLFW_KEY_N,
            M = GLFW_KEY_M,

            GRAVE_ACCENT = GLFW_KEY_GRAVE_ACCENT,
            MINUS = GLFW_KEY_MINUS,
            EQUAL = GLFW_KEY_EQUAL,
            LEFT_BRACKET = GLFW_KEY_LEFT_BRACKET,
            RIGHT_BRACKET = GLFW_KEY_RIGHT_BRACKET,
            SEMICOLON = GLFW_KEY_SEMICOLON,
            APOSTROPHE = GLFW_KEY_APOSTROPHE,
            BACKSLASH = GLFW_KEY_BACKSLASH,
            COMMA = GLFW_KEY_COMMA,
            PERIOD = GLFW_KEY_PERIOD,
            SLASH = GLFW_KEY_SLASH,

            SPACE = GLFW_KEY_SPACE,
            UP = GLFW_KEY_UP,
            LEFT = GLFW_KEY_LEFT,
            DOWN = GLFW_KEY_DOWN,
            RIGHT = GLFW_KEY_RIGHT,

            ESCAPE = GLFW_KEY_ESCAPE,
            TAB = GLFW_KEY_TAB,
            CAPS_LOCK = GLFW_KEY_CAPS_LOCK,
            LEFT_SHIFT = GLFW_KEY_LEFT_SHIFT,
            LEFT_ALT = GLFW_KEY_LEFT_ALT,
            LEFT_CONTROL = GLFW_KEY_LEFT_CONTROL,

            BACKSPACE = GLFW_KEY_BACKSPACE,
            ENTER = GLFW_KEY_ENTER,
            RIGHT_SHIFT = GLFW_KEY_RIGHT_SHIFT,
            RIGHT_ALT = GLFW_KEY_RIGHT_ALT,
            RIGHT_CONTROL = GLFW_KEY_RIGHT_CONTROL,

            UNKNOWN = GLFW_KEY_UNKNOWN
        };

        enum class MouseButton : int
        {
            LEFT = GLFW_MOUSE_BUTTON_LEFT,
            MIDDLE = GLFW_MOUSE_BUTTON_MIDDLE,
            RIGHT = GLFW_MOUSE_BUTTON_RIGHT,

            ONE = GLFW_MOUSE_BUTTON_1,
            TWO = GLFW_MOUSE_BUTTON_2,
            THREE = GLFW_MOUSE_BUTTON_3,
            FOUR = GLFW_MOUSE_BUTTON_4,
            FIVE = GLFW_MOUSE_BUTTON_5,
            SIX = GLFW_MOUSE_BUTTON_6,
            SEVEN = GLFW_MOUSE_BUTTON_7,
            EIGHT = GLFW_MOUSE_BUTTON_8,
        };

        enum class State
        {
            UP,
            DOWN,
            PRESSED,
            RELEASED
        };

        class Context
        {
        public:
            explicit constexpr Context(Input& input) :
                input_{input}
            {
            }

            [[nodiscard]]
            State key(const Key key) const noexcept
            {
                return input_.key(key);
            }

            [[nodiscard]]
            State mouseButton(const MouseButton key) const noexcept
            {
                return input_.mouseButton(key);
            }

            [[nodiscard]]
            math::Vector2f mousePosition() const noexcept
            {
                return input_.mousePosition();
            }

            [[nodiscard]]
            math::Vector2f mouseDelta() const noexcept
            {
                return input_.mouseDelta();
            }

        private:
            Input& input_;
        };

        friend class Context;

        // ---

        Input(Input&& other) noexcept :
            handle_{std::exchange(other.handle_, Null)},
            currentKeys_{std::exchange(other.currentKeys_, {})},
            previousKeys_{std::exchange(other.previousKeys_, {})},
            currentMouseButtons_{std::exchange(other.currentMouseButtons_, {})},
            previousMouseButtons_{std::exchange(other.previousMouseButtons_, {})},
            currentMousePosition_{std::exchange(other.currentMousePosition_, {})},
            previousMousePosition_{std::exchange(other.previousMousePosition_, {})}
        {
        }

        Input& operator=(Input&& other) noexcept
        {
            if(this == &other)
                return *this;
            
            handle_ = std::exchange(other.handle_, Null);
            currentKeys_ = std::exchange(other.currentKeys_, {});
            previousKeys_ = std::exchange(other.previousKeys_, {});
            currentMouseButtons_ = std::exchange(other.currentMouseButtons_, {});
            previousMouseButtons_ = std::exchange(other.previousMouseButtons_, {});
            currentMousePosition_ = std::exchange(other.currentMousePosition_, {});
            previousMousePosition_ = std::exchange(other.previousMousePosition_, {});

            return *this;
        }

        Void update()
        {
            verify(handle_, "Invalid handle");

            previousKeys_ = currentKeys_;
            previousMouseButtons_ = currentMouseButtons_;
            previousMousePosition_ = currentMousePosition_;

            for(Size i = 0; i < currentKeys_.size(); ++i)
                currentKeys_[i] = glfwGetKey(handle_, static_cast<int>(i)) == GLFW_PRESS;
        
            for(Size i = 0; i < currentMouseButtons_.size(); ++i)
                currentMouseButtons_[i] = glfwGetMouseButton(handle_, static_cast<int>(i)) == GLFW_PRESS;
            
            Float64 mousePositionX{};                
            Float64 mousePositionY{};
            glfwGetCursorPos(handle_, &mousePositionX, &mousePositionY);
            
            currentMousePosition_ = {static_cast<Float32>(mousePositionX), static_cast<Float32>(mousePositionY)};
        }

        [[nodiscard]]
        State key(const Key key) const noexcept
        {
            const Size index = static_cast<Size>(key);
            const Boolean current = currentKeys_[index];
            const Boolean previous = previousKeys_[index];

            if(current && !previous)
                return State::PRESSED;
            
            if(!current && previous)
                return State::RELEASED;

            return current ? State::DOWN : State::UP;
        }

        [[nodiscard]]
        State mouseButton(const MouseButton key) const noexcept
        {
            const Size index = static_cast<Size>(key);
            const Boolean current = currentMouseButtons_[index];
            const Boolean previous = previousMouseButtons_[index];

            if(current && !previous)
                return State::PRESSED;
            
            if(!current && previous)
                return State::RELEASED;

            return current ? State::DOWN : State::UP;
        }

        [[nodiscard]]
        math::Vector2f mousePosition() const noexcept
        {
            return currentMousePosition_;
        }

        [[nodiscard]]
        math::Vector2f mouseDelta() const noexcept
        {
            return {previousMousePosition_.x - currentMousePosition_.x, previousMousePosition_.y - currentMousePosition_.y};
        }

        [[nodiscard]]
        Context context() noexcept
        {
            return Context{*this};
        }

    private:
        constexpr explicit Input(GLFWwindow* handle) :
            handle_{handle}
        {
        }

        // ---

        GLFWwindow* handle_;

        container::Array<Boolean, static_cast<Size>(GLFW_KEY_LAST) + 1> currentKeys_;
        container::Array<Boolean, static_cast<Size>(GLFW_KEY_LAST) + 1> previousKeys_;

        container::Array<Boolean, static_cast<Size>(GLFW_MOUSE_BUTTON_LAST) + 1> currentMouseButtons_;
        container::Array<Boolean, static_cast<Size>(GLFW_MOUSE_BUTTON_LAST) + 1> previousMouseButtons_;

        math::Vector2f currentMousePosition_;
        math::Vector2f previousMousePosition_;
    };

    [[nodiscard]]
    constexpr Input::CursorMode operator|(Input::CursorMode first, Input::CursorMode second) noexcept
    {
        return binary::setFlag(first, second);
    }
}