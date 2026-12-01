#pragma once

#include <GLFW/glfw3.h>

#include "bc/engine/graphics/mesh.hpp"
#include "glad/glad.h"
#include "bc/core/exceptions.hpp"
#include "bc/engine/graphics/shader/shader.hpp"
#include "bc/engine/graphics/vertex/vertex_array.hpp"
#include "bc/experimental/color.hpp"
#include "bc/log/logger.hpp"
#include "bc/binary/bitwise.hpp"
#include "bc/core/attributes.hpp"
#include "bc/container/slot_map.hpp"
#include "bc/binary/flagwise.hpp"
#include "bc/core/types.hpp"
#include "bc/math/vector.hpp"

namespace bc::engine::graphics
{
    class Renderer : public NonCopyable, public NonMovable
    {
    public:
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

        class Context
        {
        public:
            explicit constexpr Context(Renderer& renderer) :
                renderer_{renderer}
            {
            }

            Void render(const container::SlotMap<Shader>::Handle& shaderHandle, const container::SlotMap<Mesh>::Handle& meshHandle)
            {
                renderer_.render(shaderHandle, meshHandle);
            }

            Void setClearColor(const experimental::Color& color)
            {
                renderer_.setClearColor(color);
            }

            [[nodiscard]]
            container::SlotMap<Shader>& shaderManager() noexcept
            {
                return renderer_.shaderManager();
            }

            [[nodiscard]]
            container::SlotMap<Mesh>& meshManager() noexcept
            {
                return renderer_.meshManager();
            }
            
        private:
            Renderer& renderer_;
        };  

        friend class Context;

        // ---

        explicit constexpr Renderer(const CreateInfo& info) :
            logger_{log::Logger::console("Renderer")},
            shaderManager_{}
        {
            if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
                throw RuntimeError("Failed to initialize GLAD");

            glEnable(GL_DEPTH_TEST);

            glfwSwapInterval(binary::testFlag(info.flags, Flag::VSYNC) ? GLFW_TRUE : GLFW_FALSE);
            glPolygonMode(GL_FRONT_AND_BACK, binary::testFlag(info.flags, Flag::WIREFRAME) ? GL_LINE : GL_FILL);
        }

        Void render(const container::SlotMap<Shader>::Handle& shaderHandle, const container::SlotMap<Mesh>::Handle& meshHandle)
        {
            Shader& shader{shaderManager_.get(shaderHandle)};
            Mesh& mesh{meshManager_.get(meshHandle)};

            shader.bind();
            mesh.bind();

            if(mesh.indexCount() == 0)
                glDrawArrays(GL_TRIANGLES, 0, mesh.vertexCount());
            else
                glDrawElements(GL_TRIANGLES, mesh.indexCount(), GL_UNSIGNED_INT, Null);
        }

        Void setViewportSize(const math::Vector2f& framebufferSize)
        {
            glViewport(0, 0, static_cast<int>(framebufferSize.x), static_cast<int>(framebufferSize.y));
        }

        Void setClearColor(const experimental::Color& color)
        {
            glClearColor(color.red, color.green, color.blue, color.alpha);
        }

        Void clear()
        {
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        }

        [[nodiscard]]
        container::SlotMap<Shader>& shaderManager() noexcept
        {
            return shaderManager_;
        }

        [[nodiscard]]
        container::SlotMap<Mesh>& meshManager() noexcept
        {
            return meshManager_;
        }

        [[nodiscard]]
        Context context() noexcept
        {
            return Context{*this};
        }

    private:
        log::Logger logger_;

        container::SlotMap<Shader> shaderManager_;
        container::SlotMap<Mesh> meshManager_;
    };

    [[nodiscard]]
    constexpr Renderer::Flag operator|(Renderer::Flag first, Renderer::Flag second) noexcept
    {
        return binary::setFlag(first, second);
    }
}