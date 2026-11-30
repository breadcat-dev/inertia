#pragma once

#include "bc/engine/graphics/renderer.hpp"
#include "bc/engine/platform/input.hpp"
#include "bc/engine/platform/window.hpp"

namespace bc::engine
{
    struct Context
    {
        platform::Window& window;
        platform::Input& input;
        graphics::Renderer& renderer;
    };
}