#pragma once

#include "bc/container/slot_map.hpp"
#include "bc/engine/graphics/camera.hpp"
#include "bc/engine/graphics/instance.hpp"
#include "bc/container/vector.hpp"
#include "bc/core/types.hpp"
#include "bc/engine/application.hpp"
#include "bc/engine/graphics/renderer.hpp"
#include "bc/engine/graphics/scene.hpp"
#include "bc/engine/graphics/shader/shader.hpp"
#include "bc/engine/platform/input.hpp"
#include "bc/engine/graphics/transform.hpp"
#include "bc/game/player.hpp"
#include "bc/log/logger.hpp"
#include "bc/math/angle.hpp"
#include "bc/math/quaternion.hpp"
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
            rotate_{},
            ak_{container::SlotMap<engine::graphics::Instance>::Handle::invalid()},
            playerCamera_{true},
            player_
            {
                game::Player::CreateInfo
                {
                    .transform{},
                    .instance{},
                    .camera{},
                    .height{2.0f},
                    .modelOffset{{0.0f, -1.0f, 0.0f}, math::Quaternionf::rotationY(math::Radiansf{math::Degreesf{180}}), math::Vector3f::one()},
                    .cameraOffset{},
                    .walkSpeed{7.5f},
                    .shiftSpeed{3.5f}
                }
            },
            camera_{},
            scene_{player_.camera()}
        {
        }

        Void onInitialize(engine::Context& context) override
        {
            context.renderer.setClearColor({0.1f, 0.1f, 0.1f, 1.0f});

            // ---

            container::SlotMap<engine::graphics::Shader>::Handle shaderHandle{context.assetManager.loadShader("assets/shaders/advanced")};

            ak_ = scene_.emplace
            (
                context.assetManager.loadModel("assets/meshes/ak47/mesh.obj", shaderHandle),
                engine::graphics::Transform
                {
                    {0.0f, 0.0f, -2.0f},
                    math::Quaternionf::identity(),
                    math::Vector3f::one()
                }
            );

            scene_.emplace
            (
                context.assetManager.loadModel("assets/meshes/george_floyd/mesh.obj", shaderHandle),
                engine::graphics::Transform
                {
                    {1.0f, 0.0f, -1.5f},
                    math::Quaternionf::identity(),
                    math::Vector3f::one()
                }
            );

            player_.instance().setModelHandle(scene_.get(ak_).modelHandle());

            // ---

            context.window.show();
        }

        Void onUpdate(engine::Context& context, time::SteadyDuration deltaTime) override
        {
            if(context.input.key(engine::platform::Input::Key::ESCAPE) == engine::platform::Input::State::DOWN)
                context.window.requestClose();

            if(context.input.key(engine::platform::Input::Key::TAB) == engine::platform::Input::State::PRESSED)
            {
                if(playerCamera_)
                {
                    scene_.setCamera(camera_);
                    playerCamera_ = false;
                }
                else
                {
                    scene_.setCamera(player_.camera());
                    playerCamera_ = true;
                }
            }

            rotate_ += 1 * static_cast<Float32>(deltaTime.count()) / 1'000'000'000;
            scene_.get(ak_).transform().setRotation(math::Quaternionf::rotationY(math::Radiansf{rotate_}));

            player_.update(context.input, deltaTime);

            if(frametimes_.size() < 1000)
                frametimes_.push_back(time::toNanoseconds(deltaTime));
        }

        Void onRender(engine::Context& context) override
        {
            context.renderer.render(scene_.camera(), player_.instance());
            context.renderer.render(scene_);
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

        Float32 rotate_;
        container::SlotMap<engine::graphics::Instance>::Handle ak_;

        Boolean playerCamera_;
        game::Player player_;
        engine::graphics::Camera camera_;
        engine::graphics::Scene scene_;

        container::Vector<time::Nanoseconds> frametimes_;
    };
}