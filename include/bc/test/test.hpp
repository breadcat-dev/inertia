#pragma once

#include <queue>
#include <vector>

#include "bc/container/vector.hpp"
#include "bc/core/types.hpp"
#include "bc/engine/application.hpp"
#include "bc/log/logger.hpp"
#include "bc/time/types.hpp"
#include "bc/time/utility.hpp"

namespace bc::test
{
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