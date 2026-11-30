#pragma once

#include "bc/container/array.hpp"
#include "bc/container/vector.hpp"
#include "bc/core/types.hpp"
#include "bc/engine/application.hpp"
#include "bc/engine/platform/input.hpp"
#include "bc/log/logger.hpp"
#include "bc/math/vector.hpp"
#include "bc/time/types.hpp"
#include "bc/time/utility.hpp"

namespace bc::test
{
    constexpr container::Array<Float32, 9> vertices
    {
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        0.0f, 0.5f, 0.0f
    };

    class Test : public engine::Application
    {
    public:
        explicit constexpr Test() :
            logger_{log::Logger::console("Test")}
        {
        }

        Void initialize(const engine::Context& context) override
        {
            context.renderer.setClearColor({1.0f, 0.0f, 0.0f, 1.0f});
        
            context.window.show();
        }

        Void update(const engine::Context& context, time::SteadyDuration deltaTime) override
        {
            (Void)context;

            constexpr engine::platform::Input::State DOWN{engine::platform::Input::State::DOWN};

            if(context.input.key(engine::platform::Input::Key::ESCAPE) == DOWN)
                context.window.requestClose();

            if(context.input.mouseButton(engine::platform::Input::MouseButton::LEFT) == DOWN)
                logger_.success("Left click");
            if(context.input.mouseButton(engine::platform::Input::MouseButton::RIGHT) == DOWN)
                logger_.success("Right click");

            /*math::Vector2f mousePosition{context.input.mousePosition()};
            logger_.debug("Mouse position: ({}, {})", mousePosition.x, mousePosition.y);

            math::Vector2f mouseDelta{context.input.mouseDelta()};
            logger_.debug("Mouse delta: ({}, {})", mouseDelta.x, mouseDelta.y);*/

            if(frametimes_.size() < 1000)
                frametimes_.push_back(time::toNanoseconds(deltaTime));
        }

        Void render(const engine::Context& context) override
        {
            (Void)context;
        }

        Void shutdown(const engine::Context& context) override
        {
            (Void)context;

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
    };
}