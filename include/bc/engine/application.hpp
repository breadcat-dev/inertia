#pragma once

#include "bc/core/attributes.hpp"
#include "bc/engine/context.hpp"
#include "bc/time/types.hpp"

namespace bc::engine
{
    class Application : public NonCopyable, public NonMovable
    {
    public:
        virtual ~Application() = default;

        virtual Void initialize(const Context& context) = 0;
        virtual Void update(const Context& context, time::SteadyDuration deltaTime) = 0;
        virtual Void render(const Context& context) = 0;
        virtual Void shutdown(const Context& context) = 0;
    };
}