#pragma once

#include "bc/engine/graphics/camera.hpp"
#include "bc/engine/graphics/instance.hpp"
#include "bc/engine/graphics/transform.hpp"
#include "bc/engine/platform/input.hpp"
#include "bc/math/angle.hpp"
#include "bc/math/axis.hpp"
#include "bc/math/quaternion.hpp"
#include "bc/math/vector.hpp"
#include "bc/time/types.hpp"
#include <print>

namespace bc::game
{
    class Player
    {
    public:
        struct CreateInfo
        {
            engine::graphics::Transform transform;
            engine::graphics::Instance instance;
            engine::graphics::Camera camera;

            Float32 height;
            engine::graphics::Transform modelOffset;
            engine::graphics::Transform cameraOffset;

            Float32 walkSpeed;
            Float32 shiftSpeed;
        };
        
        // ---

        explicit constexpr Player() noexcept :
            transform_{},
            instance_{},
            camera_{},
            height_{},
            modelOffset_{math::Vector3f::unit(math::Axis::y) * 1.0f, math::Quaternionf::identity(), math::Vector3f::one()},
            cameraOffset_{math::Vector3f::unit(math::Axis::y) * 2.0f, math::Quaternionf::identity(), math::Vector3f::one()},
            walkSpeed_{10.0f},
            shiftSpeed_{2.5f}
        {
            updateTransforms();
        }

        explicit constexpr Player(CreateInfo info) noexcept :
            transform_{bc::move(info.transform)},
            instance_{bc::move(info.instance)},
            camera_{bc::move(info.camera)},
            height_{bc::move(info.height)},
            modelOffset_{bc::move(info.modelOffset)},
            cameraOffset_{bc::move(info.cameraOffset)},
            walkSpeed_{bc::move(info.walkSpeed)},
            shiftSpeed_{bc::move(info.shiftSpeed)}
        {
            updateTransforms();
        }

        Void update(engine::platform::Input::Context input, time::SteadyDuration deltaTime)
        {
            camera_.update(input.mouseDelta());
            transform_.setRotation(math::Quaternionf::rotationY(math::Radiansf{camera_.yaw()}));

            const Float32 deltaTimeValue{static_cast<Float32>(deltaTime.count()) / 1'000'000'000};
            const Float32 speed{input.key(engine::platform::Input::Key::LEFT_SHIFT) == engine::platform::Input::State::DOWN ? shiftSpeed_ : walkSpeed_};

            if(input.key(engine::platform::Input::Key::W) == engine::platform::Input::State::DOWN)
                transform_.setPosition(transform_.position() + camera_.forwards() * speed * deltaTimeValue);
            if(input.key(engine::platform::Input::Key::S) == engine::platform::Input::State::DOWN)
                transform_.setPosition(transform_.position() - camera_.forwards() * speed * deltaTimeValue);
            if(input.key(engine::platform::Input::Key::A) == engine::platform::Input::State::DOWN)
                transform_.setPosition(transform_.position() - camera_.right() * speed * deltaTimeValue);
            if(input.key(engine::platform::Input::Key::D) == engine::platform::Input::State::DOWN)
                transform_.setPosition(transform_.position() + camera_.right() * speed * deltaTimeValue);
        
            std::println("pos: {}, {}, {}", transform_.position().x, transform_.position().y, transform_.position().z);

            updateTransforms();
        }   

        Void setCamera(const engine::graphics::Camera camera) noexcept
        {
            camera_ = bc::move(camera);
        }

        Void setHeight(const Float32 height) noexcept
        {
            height_ = height;
        }

        Void setModelOffset(const engine::graphics::Transform offset) noexcept
        {
            modelOffset_ = bc::move(offset);
        }

        Void setCameraOffset(const engine::graphics::Transform offset) noexcept
        {
            cameraOffset_ = bc::move(offset);
        }

        Void walkSpeed(const Float32 speed) noexcept
        {
            walkSpeed_ = speed;
        }

        Void shiftSpeed(const Float32 speed) noexcept
        {
            shiftSpeed_ = speed;
        }

        [[nodiscard]]
        engine::graphics::Transform& transform() noexcept
        {
            return transform_;
        }      
        
        [[nodiscard]]
        const engine::graphics::Transform& transform() const noexcept
        {
            return transform_;
        }

        [[nodiscard]]
        engine::graphics::Instance& instance() noexcept
        {
            return instance_;
        }

        [[nodiscard]]
        const engine::graphics::Instance& instance() const noexcept
        {
            return instance_;
        }

        [[nodiscard]]
        engine::graphics::Camera& camera() noexcept
        {
            return camera_;
        }
        
        [[nodiscard]]
        const engine::graphics::Camera& camera() const noexcept
        {
            return camera_;
        }

        [[nodiscard]]
        Float32 height() const noexcept
        {
            return height_;
        }

        [[nodiscard]]
        engine::graphics::Transform modelOffset() const noexcept
        {
            return modelOffset_;
        }

        [[nodiscard]]
        engine::graphics::Transform cameraOffset() const noexcept
        {
            return cameraOffset_;
        }

        [[nodiscard]]
        Float32 walkSpeed() const noexcept
        {
            return walkSpeed_;
        }

        [[nodiscard]]
        Float32 shiftSpeed() const noexcept
        {
            return shiftSpeed_;
        }

    private:
        Void updateTransforms() noexcept
        {
            instance_.transform().setPosition(transform_.position() + transform_.rotation() * modelOffset_.position());
            instance_.transform().setRotation(transform_.rotation() * modelOffset_.rotation());
            camera_.transform().setPosition(transform_.position() + transform_.rotation() * cameraOffset_.position());
        }

        // ---

        engine::graphics::Transform transform_;
        engine::graphics::Instance instance_;
        engine::graphics::Camera camera_;

        Float32 height_;
        engine::graphics::Transform modelOffset_;
        engine::graphics::Transform cameraOffset_;

        Float32 walkSpeed_;
        Float32 shiftSpeed_;
    };
}