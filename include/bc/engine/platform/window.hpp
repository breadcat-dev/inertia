#pragma once

#include <GLFW/glfw3.h>
#include <utility>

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
            glfwSwapBuffers(handle_);
        }

        Void show() const noexcept
        {
            verify(handle_, "Invalid handle");

            glfwShowWindow(handle_);
        }

        Void hide() const noexcept
        {
            verify(handle_, "Invalid handle");

            glfwHideWindow(handle_);
        }

        Boolean shouldClose() const noexcept
        {
            verify(handle_, "Invalid handle");

            return glfwWindowShouldClose(handle_);
        }

        Void requestClose() const noexcept
        {
            verify(handle_, "Invalid handle");

            glfwSetWindowShouldClose(handle_, GLFW_TRUE);
        }

        math::Vector2f framebufferSize() const noexcept
        {
            int width;
            int height;

            glfwGetFramebufferSize(handle_, &width, &height);

            return {static_cast<Float32>(width), static_cast<Float32>(height)};
        }

    private:
        explicit constexpr Window(GLFWwindow* handle) :
            handle_{handle}
        {
        }

        // ---

        GLFWwindow* handle_;
    };
}