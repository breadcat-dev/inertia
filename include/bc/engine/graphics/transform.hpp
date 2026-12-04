#pragma once

#include "bc/math/matrix.hpp"
#include "bc/math/vector.hpp"
#include "bc/math/quaternion.hpp"

namespace bc::engine::graphics
{
    class Transform
    {
    public:
        friend class Renderer;

        // ---

        explicit constexpr Transform() :
            position_{},
            rotation_{math::Quaternionf::identity()},
            scale_{math::Vector3f::one()}
        {
        }

        explicit constexpr Transform(math::Vector3f position, math::Quaternionf rotation, math::Vector3f scale) :
            position_{position},
            rotation_{rotation},
            scale_{scale}
        {
        }

        Void setPosition(math::Vector3f position) noexcept
        {
            position_ = bc::move(position);
        }

        Void setRotation(math::Quaternionf rotation) noexcept
        {
            rotation_ = bc::move(rotation);
        }

        Void setScale(math::Vector3f scale) noexcept
        {
            scale_ = bc::move(scale);
        }

        [[nodiscard]]
        math::Vector3f position() const noexcept
        {
            return position_;
        }

        [[nodiscard]]
        math::Quaternionf rotation() const noexcept
        {
            return rotation_;
        }

        [[nodiscard]]
        math::Vector3f scale() const noexcept
        {
            return scale_;
        }
    
    private:
        math::Matrix4f toMatrix4() const noexcept
        {
            return math::Matrix4f::translation(position_) * rotation_.toMatrix4() * math::Matrix4f::scale(scale_);
        }

        // ---

        math::Vector3f position_;
        math::Quaternionf rotation_;
        math::Vector3f scale_;
    };
}