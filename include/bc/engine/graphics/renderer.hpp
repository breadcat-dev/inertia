#pragma once

#include <glad/glad.h>

#include "bc/core/exceptions.hpp"
#include "bc/engine/platform/platform.hpp"
#include "bc/experimental/color.hpp"
#include "bc/log/logger.hpp"
#include "bc/binary/bitwise.hpp"
#include "bc/core/attributes.hpp"
#include "bc/binary/flagwise.hpp"
#include "bc/core/types.hpp"
#include "bc/math/vector.hpp"

namespace bc::engine::graphics
{
    class Renderer : public NonCopyable, public NonMovable
    {
    public:
        friend class platform::Platform;
        
        enum class Flag : UInt32
        {
            NONE = 0,
            VSYNC = binary::bitmask<UInt32>(0),
            WIREFRAME = binary::bitmask<UInt32>(1)
        };

        struct CreateInfo
        {
            Flag flags;
        };

        // ---

        explicit constexpr Renderer(const CreateInfo& info) :
            logger_{log::Logger::console("Renderer")}
        {
            if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
                throw RuntimeError("Failed to initialize GLAD");

            glEnable(GL_DEPTH_TEST);

            glfwSwapInterval(binary::testFlag(info.flags, Flag::VSYNC) ? GLFW_TRUE : GLFW_FALSE);
            glPolygonMode(GL_FRONT_AND_BACK, binary::testFlag(info.flags, Flag::WIREFRAME) ? GL_LINE : GL_FILL);
        }

        Void setViewportSize(const math::Vector2f& framebufferSize)
        {
            glViewport(0, 0, static_cast<int>(framebufferSize.x), static_cast<int>(framebufferSize.y));
        }

        Void setClearColor(const experimental::Color& color) const noexcept
        {
            glClearColor(color.red, color.green, color.blue, color.alpha);
        }

        Void clear() const noexcept
        {
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        }

    private:
        log::Logger logger_;

    };
}