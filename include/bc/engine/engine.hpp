#pragma once

#include <thread>

#include "bc/engine/application.hpp"
#include "bc/engine/asset_manager.hpp"
#include "bc/engine/context.hpp"
#include "bc/engine/graphics/renderer.hpp"
#include "bc/engine/platform/input.hpp"
#include "bc/engine/platform/platform.hpp"
#include "bc/engine/platform/window.hpp"
#include "bc/core/attributes.hpp"
#include "bc/log/logger.hpp"
#include "bc/time/timer.hpp"
#include "bc/time/types.hpp"
#include "bc/time/utility.hpp"

namespace bc::engine
{
    class Engine : public NonCopyable, public NonMovable
    {
    public:
        struct CreateInfo
        {
            platform::Window::CreateInfo windowInfo;
            platform::Input::CreateInfo inputInfo;
            graphics::Renderer::CreateInfo rendererInfo;

            Size maxFramerate;
        };

        // ---

        explicit Engine(CreateInfo info) :
            targetFrametime_{},
            logger_{log::Logger::console("Engine")},
            platform_{},
            window_{platform_.createWindow(bc::move(info.windowInfo))},
            input_{platform_.createInput(bc::move(info.inputInfo), window_)},
            renderer_{bc::move(info.rendererInfo)},
            assetManager_{renderer_},
            context_{window_.context(), input_.context(), renderer_.context(), assetManager_}    
        {
            if(info.maxFramerate != 0)
                targetFrametime_ = time::toNanoseconds(time::Seconds{1}) / info.maxFramerate;
        }

        ~Engine()
        {
            platform_.destroyWindow(window_);
        }

        Void run(Application& application)
        {
            initialize(application);

            while(!window_.shouldClose())
            {
                time::SteadyDuration deltaTime{timer_.duration()};
                timer_.reset();

                update(application, deltaTime);
                render(application);

                if(time::toNanoseconds(deltaTime) < targetFrametime_)
                    std::this_thread::sleep_for(targetFrametime_ - deltaTime);
            }

            shutdown(application);
        }

    private:
        Void initialize(Application& application)
        {
            application.onInitialize(context_);
        }

        Void update(Application& application, time::SteadyDuration deltaTime)
        {
            platform_.pollEvents();
            input_.update();

            renderer_.setViewportSize(window_.framebufferSize());

            application.onUpdate(context_, deltaTime);
        }

        Void render(Application& application)
        {
            renderer_.clear();

            application.onRender(context_);

            window_.swapBuffers();
        }

        Void shutdown(Application& application)
        {
            application.onShutdown(context_);
        }  

        time::Nanoseconds targetFrametime_;

        log::Logger logger_;
        time::Timer timer_;

        platform::Platform platform_;
        platform::Window& window_;
        platform::Input& input_;
        graphics::Renderer renderer_;

        AssetManager assetManager_;
        Context context_;
    };
}