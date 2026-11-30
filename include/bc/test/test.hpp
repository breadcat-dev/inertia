#pragma once

#include <queue>

#include "bc/engine/application.hpp"
#include "bc/time/types.hpp"

namespace bc::test
{
    class Test : public engine::Application
    {
    public:
        Void initialize(const engine::Context& context) override
        {
            context.renderer.setClearColor({1.0f, 0.0f, 0.0f, 1.0f});
        
            context.window.show();
        }

        Void update(const engine::Context& context, time::SteadyDuration deltaTime) override
        {
            /*(Void)context;

            if(frametimes_.size() > 1000)
                frametimes_.pop();
            frametimes_.push(delta_time);

            logger_.debug("Updated Kitsu");*/
        }

        Void render(const engine::Context& context) override
        {
            (Void)context;
        }

        Void shutdown(const engine::Context& context) override
        {
            (Void)context;

            /*time::nanoseconds total{};
            usize count{};
            while(!frametimes_.empty())
            {
                total += frametimes_.front();
                ++count;
                frametimes_.pop();
            }

            time::nanoseconds average_frametime = total / count;
            usize average_framerate = time::to_count(time::to_nanoseconds(time::seconds{1})) / time::to_count(average_frametime);
            logger_.debug("Average FPS: <{}>.", average_framerate);

            logger_.debug("Shutdown Kitsu.");
            logger_.unindent();*/
        }

    private:
        std::queue<time::Nanoseconds> frametimes_;
    };
}