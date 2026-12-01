#pragma once

#include "bc/container/array.hpp"
#include "bc/container/slot_map.hpp"
#include "bc/container/vector.hpp"
#include "bc/container/view.hpp"
#include "bc/core/types.hpp"
#include "bc/engine/application.hpp"
#include "bc/engine/graphics/buffer/vertex_buffer.hpp"
#include "bc/engine/graphics/mesh.hpp"
#include "bc/engine/graphics/renderer.hpp"
#include "bc/engine/graphics/shader/shader.hpp"
#include "bc/engine/graphics/shader/shader_source.hpp"
#include "bc/engine/graphics/vertex/vertex.hpp"
#include "bc/engine/graphics/vertex/vertex_array.hpp"
#include "bc/engine/graphics/vertex/vertex_layout.hpp"
#include "bc/engine/platform/input.hpp"
#include "bc/log/logger.hpp"
#include "bc/memory/pointer.hpp"
#include "bc/time/types.hpp"
#include "bc/time/utility.hpp"

namespace bc::test
{
    inline container::Array<engine::graphics::Vertex, 4> vertexData
    {
        engine::graphics::Vertex
        {
            .position = {-0.5f, -0.5f, 0.0f},
            .uv = {}
        },

        engine::graphics::Vertex
        {
            .position = {0.5f, -0.5f, 0.0f},
            .uv = {}
        },

        engine::graphics::Vertex
        {
            .position = {0.5f, 0.5f, 0.0f},
            .uv = {}
        },

        engine::graphics::Vertex
        {
            .position = {-0.5f, 0.5f, 0.0f},
            .uv = {}
        }
    };

    inline container::Array<UInt32, 6> indexData
    {
        0, 1, 2,
        2, 3, 0
    };

    inline container::View<engine::graphics::Vertex> vertices{vertexData.data(), vertexData.size()};
    inline container::View<UInt32> indices{indexData.data(), indexData.size()};

    class Test : public engine::Application
    {
    public:
        explicit constexpr Test() :
            logger_{log::Logger::console("Test")},
            shaderHandle_{container::SlotMap<engine::graphics::Shader>::INVALID_HANDLE},
            mesh_{}
        {
        }

        Void onInitialize(engine::Context& context) override
        {
            context.renderer.setClearColor({0.1f, 0.1f, 0.1f, 1.0f});

            engine::graphics::ShaderSource vertex{"assets/shaders/basic/vertex.glsl"};
            engine::graphics::ShaderSource fragment{"assets/shaders/basic/fragment.glsl"};
            shaderHandle_ = context.renderer.shaderManager().emplace(vertex, fragment);

            mesh_ = memory::makeUnique<engine::graphics::Mesh>(vertices, indices);

            context.window.show();
        }

        Void onUpdate(engine::Context& context, time::SteadyDuration deltaTime) override
        {
            if(context.input.key(engine::platform::Input::Key::ESCAPE) == engine::platform::Input::State::DOWN)
                context.window.requestClose();

            if(frametimes_.size() < 1000)
                frametimes_.push_back(time::toNanoseconds(deltaTime));
        }

        Void onRender(engine::Context& context) override
        {
            context.renderer.render(shaderHandle_, *mesh_);
        }

        Void onShutdown(engine::Context& context) override
        {
            mesh_.reset();

            Size averageFrametime{};
            for(time::Nanoseconds frametime : frametimes_)
                averageFrametime += time::toCount(frametime);
            averageFrametime /= frametimes_.size();

            Size averageFramerate = time::toCount(time::toNanoseconds(time::Seconds{1})) / averageFrametime;
            logger_.debug("Average FPS: <{}>.", averageFramerate);
        }

    private:
        log::Logger logger_;

        container::Vector<time::Nanoseconds> frametimes_;

        container::SlotMap<engine::graphics::Shader>::Handle shaderHandle_;
        memory::UniquePointer<engine::graphics::Mesh> mesh_;
    };
}