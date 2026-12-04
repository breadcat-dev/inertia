#include <cstdlib>

#include "bc/core/utility.hpp"
#include "bc/engine/graphics/renderer.hpp"
#include "bc/engine/platform/input.hpp"
#include "bc/engine/platform/window.hpp"
#include "bc/log/level.hpp"
#include "bc/log/logger.hpp"
#include "bc/engine/engine.hpp"
#include "bc/test/test.hpp"

using namespace bc;

int main()
{
    log::Logger logger{log::Logger::console()};
    logger.separator(log::Level::DEBUG, "Test");
    logger.debug("Made by breadcat <3");

    // ---

    engine::platform::Window::CreateInfo windowInfo
    {
        .title = "Test",
        .size = {800.0f, 600.0f},
        .flags = engine::platform::Window::Flag::RESIZABLE
    };

    engine::platform::Input::CreateInfo inputInfo
    {
        .cursorMode = engine::platform::Input::CursorMode::DISABLED
    };

    engine::graphics::Renderer::CreateInfo rendererInfo
    {
        .flags = engine::graphics::Renderer::Flag::NONE // VSYNC // | engine::graphics::Renderer::Flag::WIREFRAME
    };

    engine::Engine::CreateInfo engineInfo
    {
        .windowInfo = bc::move(windowInfo),
        .inputInfo = bc::move(inputInfo),
        .rendererInfo = bc::move(rendererInfo),

        .maxFramerate = 0 // 144
    };

    try
    {
        engine::Engine engine{bc::move(engineInfo)};
        test::Test game{};

        engine.run(game);
    }
    catch(const std::exception& exception)
    {
        logger.separator(log::Level::ERROR);
        std::println("{}", exception.what());
        logger.separator(log::Level::ERROR);
    }

    // ---

    logger.separator(log::Level::DEBUG);
    return EXIT_SUCCESS;
}