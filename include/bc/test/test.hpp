#pragma once

#include "bc/engine/graphics/material.hpp"
#include "bc/container/slot_map.hpp"
#include "bc/container/vector.hpp"
#include "bc/core/types.hpp"
#include "bc/engine/application.hpp"
#include "bc/engine/graphics/renderer.hpp"
#include "bc/engine/graphics/shader/shader.hpp"
#include "bc/engine/graphics/shader/shader_source.hpp"
#include "bc/engine/platform/input.hpp"
#include "bc/log/logger.hpp"
#include "bc/time/types.hpp"
#include "bc/time/utility.hpp"

namespace bc::test
{
    class Test : public engine::Application
    {
    public:
        explicit constexpr Test() :
            logger_{log::Logger::console("Test")},
            modelHandle_{container::SlotMap<engine::graphics::Model>::INVALID_HANDLE},
            materialHandle_{container::SlotMap<engine::graphics::Material>::INVALID_HANDLE}
        {
        }

        Void onInitialize(engine::Context& context) override
        {
            context.renderer.setClearColor({0.1f, 0.1f, 0.1f, 1.0f});

            // ---

            engine::graphics::ShaderSource vertex{"assets/shaders/basic/vertex.glsl"};
            engine::graphics::ShaderSource fragment{"assets/shaders/basic/fragment.glsl"};
            container::SlotMap<engine::graphics::Shader>::Handle shaderHandle{context.renderer.shaderManager().emplace(vertex, fragment)};

            // ---

            modelHandle_ = context.assetManager.loadModel("assets/meshes/ak47/mesh.obj", shaderHandle);

            // ---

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
            context.renderer.render(modelHandle_);
        }

        Void onShutdown(engine::Context& context) override
        {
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

        container::SlotMap<engine::graphics::Model>::Handle modelHandle_;
        container::SlotMap<engine::graphics::Material>::Handle materialHandle_;
    };
}