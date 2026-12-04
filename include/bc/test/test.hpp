#pragma once

#include "bc/engine/graphics/camera.hpp"
#include "bc/engine/graphics/instance.hpp"
#include "bc/container/vector.hpp"
#include "bc/core/types.hpp"
#include "bc/engine/application.hpp"
#include "bc/engine/graphics/renderer.hpp"
#include "bc/engine/platform/input.hpp"
#include "bc/engine/graphics/transform.hpp"
#include "bc/log/logger.hpp"
#include "bc/math/angle.hpp"
#include "bc/math/axis.hpp"
#include "bc/math/vector.hpp"
#include "bc/time/types.hpp"
#include "bc/time/utility.hpp"

namespace bc::test
{
    class Test : public engine::Application
    {
    public:
        explicit constexpr Test() :
            logger_{log::Logger::console("Test")},
            camera_{},
            instance_{},
            frametimes_{}
        {
        }

        Void onInitialize(engine::Context& context) override
        {
            context.renderer.setClearColor({0.1f, 0.1f, 0.1f, 1.0f});

            // ---

            camera_.transform().setPosition({0.0f, 0.0f, -3.0f});

            instance_ = engine::graphics::Instance
            {
                context.assetManager.loadModel("assets/meshes/ak47/mesh.obj", context.assetManager.loadShader("assets/shaders/advanced")),
                engine::graphics::Transform
                {
                    {0.0f, 0.0f, 0.0f},
                    math::Quaternionf::rotationY(math::Radiansf{math::Degreesf{90}}),
                    {1.0f, 1.0f, 1.0f}
                }
            };

            // ---

            context.window.show();
        }

        Void onUpdate(engine::Context& context, time::SteadyDuration deltaTime) override
        {
            const Float32 deltaTimeValue{static_cast<Float32>(deltaTime.count()) / 1'000'000'000};
            const Float32 walkSpeed{5.0f};
            const math::Vector3f walkVectorX{math::Vector3f::unit(math::axis::x) * walkSpeed * deltaTimeValue};
            const math::Vector3f walkVectorZ{math::Vector3f::unit(math::axis::z) * walkSpeed * deltaTimeValue};
            
            if(context.input.key(engine::platform::Input::Key::ESCAPE) == engine::platform::Input::State::DOWN)
                context.window.requestClose();

            if(context.input.key(engine::platform::Input::Key::W) == engine::platform::Input::State::DOWN)
                camera_.transform().setPosition(camera_.transform().position() + walkVectorZ);
            if(context.input.key(engine::platform::Input::Key::S) == engine::platform::Input::State::DOWN)
                camera_.transform().setPosition(camera_.transform().position() - walkVectorZ);
            if(context.input.key(engine::platform::Input::Key::A) == engine::platform::Input::State::DOWN)
                camera_.transform().setPosition(camera_.transform().position() + walkVectorX);
            if(context.input.key(engine::platform::Input::Key::D) == engine::platform::Input::State::DOWN)
                camera_.transform().setPosition(camera_.transform().position() - walkVectorX);

            if(frametimes_.size() < 1000)
                frametimes_.push_back(time::toNanoseconds(deltaTime));
        }

        Void onRender(engine::Context& context) override
        {
            context.renderer.render(camera_, instance_);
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

        engine::graphics::Camera camera_;
        engine::graphics::Instance instance_;

        container::Vector<time::Nanoseconds> frametimes_;
    };
}