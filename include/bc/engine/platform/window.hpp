#pragma once

#include <GLFW/glfw3.h>
#include <utility>

#include "bc/binary/flagwise.hpp"
#include "bc/core/attributes.hpp"
#include "bc/core/verification.hpp"
#include "bc/math/vector.hpp"
#include "bc/core/types.hpp"
#include "bc/binary/bitwise.hpp"

namespace bc::engine::platform
{
    class Window : public NonCopyable
    {
    public:
        friend class Platform;

        enum class Flag : UInt32
        {
            NONE = 0,
            DECORATED = binary::bitmask<UInt32>(0),
            RESIZABLE = binary::bitmask<UInt32>(1),
            VISIBLE = binary::bitmask<UInt32>(2)
        };

        struct CreateInfo
        {
            StringView title;
            math::Vector2f size;
            Flag flags;
        };

        class Context
        {
        public:
            explicit constexpr Context(Window& window) :
                window_{window}
            {
            }

            Void show() noexcept
            {
                window_.show();
            }

            Void hide() noexcept
            {
                window_.hide();
            }

            Void requestClose() noexcept
            {
                window_.requestClose();
            }
            
        private:
            Window& window_;
        };  

        friend class Context;

        // ---

        Window(Window&& other) noexcept :
            handle_{std::exchange(other.handle_, Null)}
        {
        }

        Window& operator=(Window&& other) noexcept
        {
            if(this == &other)
                return *this;

            if(handle_)
                glfwDestroyWindow(handle_);
            
            handle_ = std::exchange(other.handle_, Null);

            return *this;
        }

        Void swapBuffers() noexcept
        {
            verify(handle_, "Invalid handle");

            glfwSwapBuffers(handle_);
        }

        Void show() noexcept
        {
            verify(handle_, "Invalid handle");

            glfwShowWindow(handle_);
        }

        Void hide() noexcept
        {
            verify(handle_, "Invalid handle");

            glfwHideWindow(handle_);
        }

        Void requestClose() noexcept
        {
            verify(handle_, "Invalid handle");

            glfwSetWindowShouldClose(handle_, GLFW_TRUE);
        }

        [[nodiscard]]
        Boolean shouldClose() noexcept
        {
            verify(handle_, "Invalid handle");

            return glfwWindowShouldClose(handle_);
        }

        [[nodiscard]]
        math::Vector2f framebufferSize() noexcept
        {
            int width;
            int height;

            glfwGetFramebufferSize(handle_, &width, &height);

            return {static_cast<Float32>(width), static_cast<Float32>(height)};
        }

        [[nodiscard]]
        Context context() noexcept
        {
            return Context{*this};
        }

    private:
        explicit constexpr Window(GLFWwindow* handle) :
            handle_{handle}
        {
        }

        // ---

        GLFWwindow* handle_;
    };
    
    [[nodiscard]]
    constexpr Window::Flag operator|(Window::Flag first, Window::Flag second) noexcept
    {
        return binary::setFlag(first, second);
    }
}