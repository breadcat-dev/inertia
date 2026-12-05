#pragma once

#include <GLFW/glfw3.h>

#include "bc/engine/graphics/camera.hpp"
#include "bc/engine/graphics/instance.hpp"
#include "bc/engine/graphics/material.hpp"
#include "bc/engine/graphics/mesh.hpp"
#include "bc/engine/graphics/model.hpp"
#include "bc/engine/graphics/scene.hpp"
#include "bc/engine/graphics/texture/texture.hpp"
#include "bc/math/matrix.hpp"
#include "glad/glad.h"
#include "bc/core/exceptions.hpp"
#include "bc/engine/graphics/shader/shader.hpp"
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

            Void render(Scene& scene)
            {
                renderer_.render(scene);
            }

            Void render(const Camera& camera, const Instance& instance)
            {
                renderer_.render(camera, instance);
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
            container::SlotMap<Texture>& textureManager() noexcept
            {
                return renderer_.textureManager();
            }

            [[nodiscard]]
            container::SlotMap<Material>& materialManager() noexcept
            {
                return renderer_.materialManager();
            }

            [[nodiscard]]
            container::SlotMap<Mesh>& meshManager() noexcept
            {
                return renderer_.meshManager();
            }

            [[nodiscard]]
            container::SlotMap<Model>& modelManager() noexcept
            {
                return renderer_.modelManager();
            }
            
        private:
            Renderer& renderer_;
        };  

        friend class Context;

        // ---

        explicit constexpr Renderer(CreateInfo info) :
            logger_{log::Logger::console("Renderer")},
            shaderManager_{},
            materialManager_{},
            meshManager_{},
            modelManager_{},
            aspectRatio_{1.0f}
        {
            if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
                throw RuntimeError("Failed to initialize GLAD");

            glEnable(GL_DEPTH_TEST);

            glfwSwapInterval(binary::testFlag(info.flags, Flag::VSYNC) ? GLFW_TRUE : GLFW_FALSE);
            glPolygonMode(GL_FRONT_AND_BACK, binary::testFlag(info.flags, Flag::WIREFRAME) ? GL_LINE : GL_FILL);
        }

        Void render(Scene& scene)
        {
            container::SlotMap<Instance>& instances{scene.instances()};

            for(Size i = 0; i < instances.size(); i++)
                if(instances.exists(i))
                    render(scene.camera(), instances[i]);
        }

        Void render(const Camera& camera, const Instance& instance)
        {
            Model& model{modelManager_.get(instance.modelHandle())};
            
            math::Matrix4f viewMatrix{camera.toMatrix4()};
            math::Matrix4f perspectiveMatrix{math::Matrix4f::perspective(camera.fieldOfView(), aspectRatio_, camera.nearPlane(), camera.farPlane())};

            for(const Part& part : model.parts())
            {
                Mesh& mesh{meshManager_.get(part.meshHandle())};
                Material& material{materialManager_.get(part.materialHandle())};
                Texture& diffuseTexture{textureManager_.get(material.diffuseTextureHandle())};
                Shader& shader{shaderManager_.get(material.shaderHandle())};

                shader.bind();

                math::Matrix4f modelMatrix{instance.transform().toMatrix4()};

                shader.set("uModelMatrix", modelMatrix);
                shader.set("uViewMatrix", viewMatrix);
                shader.set("uPerspectiveMatrix", perspectiveMatrix);
                
                shader.set("uDiffuseColor", material.diffuseColor());
                shader.set("uAmbientColor", experimental::Color{1.0f, 0.5f, 0.5f, 1.0f});
                shader.set("uAmbientStrength", 0.1f);
                shader.set("uLightPosition", math::Vector3f{0.0f, 0.0f, 0.0f});
                shader.set("uLightColor", experimental::Color{0.9f, 0.7f, 0.5f, 1.0f});
                shader.set("uSpecularStrength", 0.5f);
                shader.set("uShininess", 32.0f);
                shader.set("uCameraPosition", camera.transform().position());

                mesh.bind();
                diffuseTexture.bind(0);

                if(mesh.indexCount() == 0)
                    glDrawArrays(GL_TRIANGLES, 0, mesh.vertexCount());
                else
                    glDrawElements(GL_TRIANGLES, mesh.indexCount(), GL_UNSIGNED_INT, Null);
            }
        }

        Void setViewportSize(const math::Vector2f& framebufferSize)
        {
            glViewport(0, 0, static_cast<int>(framebufferSize.x), static_cast<int>(framebufferSize.y));
            aspectRatio_ = framebufferSize.x / framebufferSize.y;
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
        container::SlotMap<Material>& materialManager() noexcept
        {
            return materialManager_;
        }

        [[nodiscard]]
        container::SlotMap<Texture>& textureManager() noexcept
        {
            return textureManager_;
        }

        [[nodiscard]]
        container::SlotMap<Mesh>& meshManager() noexcept
        {
            return meshManager_;
        }

        [[nodiscard]]
        container::SlotMap<Model>& modelManager() noexcept
        {
            return modelManager_;
        }

        [[nodiscard]]
        Context context() noexcept
        {
            return Context{*this};
        }

    private:
        log::Logger logger_;

        container::SlotMap<Shader> shaderManager_;
        container::SlotMap<Texture> textureManager_;
        container::SlotMap<Material> materialManager_;
        container::SlotMap<Mesh> meshManager_;
        container::SlotMap<Model> modelManager_;

        Float32 aspectRatio_;
    };

    [[nodiscard]]
    constexpr Renderer::Flag operator|(Renderer::Flag first, Renderer::Flag second) noexcept
    {
        return binary::setFlag(first, second);
    }
}