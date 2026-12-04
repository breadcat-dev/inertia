#pragma once

#include "bc/engine/graphics/transform.hpp"
#include "bc/math/angle.hpp"
#include "bc/math/axis.hpp"
#include "bc/math/matrix.hpp"
#include "bc/math/vector.hpp"

namespace bc::engine::graphics
{
    class Camera
    {
    public:
        friend class Renderer;

        struct CreateInfo
        {
            math::Radiansf fieldOfView;
            Float32 sensitivity;
            Float32 nearPlane;
            Float32 farPlane;
            Transform transform;
            Float32 yaw;
            Float32 pitch;
        };

        // ---

        explicit constexpr Camera() noexcept :
            fieldOfView_(math::Radiansf{math::Degreesf{90}}),
            sensitivity_{0.001f},
            nearPlane_{0.01f},
            farPlane_{100.0f},
            transform_{},
            yaw_{},
            pitch_{}
        {
        }

        explicit constexpr Camera(CreateInfo info) noexcept :
            fieldOfView_{bc::move(info.fieldOfView)},
            sensitivity_{bc::move(info.sensitivity)},
            nearPlane_{bc::move(info.nearPlane)},
            farPlane_{bc::move(info.farPlane)},
            transform_{bc::move(info.transform)},
            yaw_{},
            pitch_{}
        {
        }

        Void update(const math::Vector2f& mouseDelta)
        {
            yaw_ += mouseDelta.x * sensitivity_;
            pitch_ += mouseDelta.y * sensitivity_;
            pitch_ = math::clamp(-89.0f, 89.0f, pitch_);

            transform().setRotation(math::Quaternionf::rotationY(math::Radiansf{yaw_}) * math::Quaternionf::rotationX(math::Radiansf{pitch_}));
        }

        Void setSensitivity(Float32 sensitivity) noexcept
        {
            sensitivity_ = sensitivity;
        }

        [[nodiscard]]
        Float32 sensitivity() const noexcept
        {
            return sensitivity_;
        }

        [[nodiscard]]
        Transform& transform() noexcept
        {
            return transform_;
        }      
        
        [[nodiscard]]
        const Transform& transform() const noexcept
        {
            return transform_;
        }

        [[nodiscard]]
        math::Vector3f forwards() const noexcept
        {
            return transform_.rotation() * -math::Vector3f::unit(math::Axis::z);
        }

        [[nodiscard]]
        math::Vector3f right() const noexcept
        {
            return transform_.rotation() * math::Vector3f::unit(math::Axis::x);
        }

        [[nodiscard]]
        math::Vector3f up() const noexcept
        {
            return transform_.rotation() * math::Vector3f::unit(math::Axis::y);
        }

        [[nodiscard]]
        Float32 yaw() const noexcept
        {
            return yaw_;
        }

        [[nodiscard]]
        Float32 pitch() const noexcept
        {
            return pitch_;
        }

    private:
        math::Matrix4f toMatrix4() const noexcept
        {
            const math::Vector3f backwardsVector{-forwards()};
            const math::Vector3f rightVector{right()};
            const math::Vector3f upVector{up()};

            return math::Matrix4f
            {
                rightVector.x, rightVector.y, rightVector.z, 0.0f,
                upVector.x, upVector.y, upVector.z, 0.0f,
                backwardsVector.x, backwardsVector.y, backwardsVector.z, 0.0f,
                0.0f, 0.0f, 0.0f, 1.0f
            } * math::Matrix4f::translation(-transform_.position());
        }

        math::Radiansf fieldOfView() const noexcept
        {
            return fieldOfView_;
        }

        Float32 nearPlane() const noexcept
        {
            return nearPlane_;
        }

        Float32 farPlane() const noexcept
        {
            return farPlane_;
        }

        // ---

        math::Radiansf fieldOfView_;
        Float32 sensitivity_;
        Float32 nearPlane_;
        Float32 farPlane_;
        Transform transform_;
        Float32 yaw_;
        Float32 pitch_;
    };
}