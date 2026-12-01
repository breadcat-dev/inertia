#pragma once

#include <GLFW/glfw3.h>
#include <algorithm>
#include <glad/glad.h>

#include "bc/binary/flagwise.hpp"
#include "bc/container/vector.hpp"
#include "bc/core/attributes.hpp"
#include "bc/core/exceptions.hpp"
#include "bc/core/utility.hpp"
#include "bc/engine/platform/input.hpp"
#include "bc/engine/platform/window.hpp"
#include "bc/log/logger.hpp"
#include "bc/memory/pointer.hpp"

namespace bc::engine::platform
{
    class Platform : public NonCopyable, public NonMovable
    {
    public:
        explicit constexpr Platform() :
            logger_{log::Logger::console("Platform")},
            windows_{}
        {
            if(!glfwInit())
                throw RuntimeError("Failed to initialize GLFW");
        }

        ~Platform()
        {
            while(!inputs_.empty())
                destroyInput(*inputs_.back());

            while(!windows_.empty())
                destroyWindow(*windows_.back());

            glfwTerminate();
        }

        [[nodiscard]]
        Window& createWindow(const Window::CreateInfo& info)
        {
            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

            glfwWindowHint(GLFW_DECORATED, binary::testFlag(info.flags, Window::Flag::DECORATED) ? GLFW_TRUE : GLFW_FALSE);
            glfwWindowHint(GLFW_RESIZABLE, binary::testFlag(info.flags, Window::Flag::RESIZABLE) ? GLFW_TRUE : GLFW_FALSE);
            glfwWindowHint(GLFW_VISIBLE, binary::testFlag(info.flags, Window::Flag::VISIBLE) ? GLFW_TRUE : GLFW_FALSE);

            // ---

            int width = static_cast<int>(info.size.x);
            int height = static_cast<int>(info.size.y);

            GLFWwindow* handle = glfwCreateWindow(width, height, info.title.data(), Null, Null);
            if(!handle)
                throw RuntimeError("Failed to create window handle");

            glfwMakeContextCurrent(handle);
            
            // ---

            Window window{handle};
            windows_.emplace_back(memory::makeUnique<Window>(bc::move(window)));

            return *windows_.back();
        }

        Void destroyWindow(Window& window)
        {
            container::Vector<memory::UniquePointer<Window>>::iterator iterator = std::find_if(windows_.begin(), windows_.end(), [&window](const memory::UniquePointer<Window>& pointer){return &window == pointer.get();});
            verify(iterator != windows_.end(), "Invalid window");

            glfwDestroyWindow(window.handle_);
            window.handle_ = Null;
            windows_.erase(iterator);
        }

        [[nodiscard]]
        Input& createInput(const Input::CreateInfo& info, Window& window)
        {
            container::Vector<memory::UniquePointer<Window>>::iterator iterator = std::find_if(windows_.begin(), windows_.end(), [&window](const memory::UniquePointer<Window>& pointer){return &window == pointer.get();});
            verify(iterator != windows_.end(), "Invalid window");

            glfwSetInputMode(window.handle_, GLFW_CURSOR, static_cast<int>(info.cursorMode));

            Input input{window.handle_};
            inputs_.emplace_back(memory::makeUnique<Input>(bc::move(input)));

            return *inputs_.back();
        }

        Void destroyInput(Input& input)
        {
            container::Vector<memory::UniquePointer<Input>>::iterator iterator = std::find_if(inputs_.begin(), inputs_.end(), [&input](const memory::UniquePointer<Input>& pointer){return &input == pointer.get();});
            verify(iterator != inputs_.end(), "Invalid input");

            input.handle_ = Null;
            inputs_.erase(iterator);
        }

        Void pollEvents()
        {
            glfwPollEvents();
        }

    private:
        log::Logger logger_;

        container::Vector<memory::UniquePointer<Window>> windows_;
        container::Vector<memory::UniquePointer<Input>> inputs_;
    };
}