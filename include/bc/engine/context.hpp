#pragma once

#include "bc/engine/asset_manager.hpp"
#include "bc/engine/graphics/renderer.hpp"
#include "bc/engine/platform/input.hpp"
#include "bc/engine/platform/window.hpp"

namespace bc::engine
{
    struct Context
    {
        platform::Window::Context window;
        platform::Input::Context input;
        graphics::Renderer::Context renderer;

        AssetManager& assetManager;
    };
}