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

        virtual Void onInitialize(const Context& context) = 0;
        virtual Void onUpdate(const Context& context, time::SteadyDuration deltaTime) = 0;
        virtual Void onRender(const Context& context) = 0;
        virtual Void onShutdown(const Context& context) = 0;
    };
}