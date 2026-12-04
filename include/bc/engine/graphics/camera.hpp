#pragma once

#include "bc/engine/graphics/transform.hpp"
#include "bc/math/angle.hpp"

namespace bc::engine::graphics
{
    class Camera
    {
    public:
        friend class Renderer;

        struct CreateInfo
        {
            math::Radiansf fieldOfView;
            Float32 nearPlane;
            Float32 farPlane;
            Transform transform;
        };

        // ---

        explicit constexpr Camera() noexcept :
            fieldOfView_(math::Radiansf{math::Degreesf{90}}),
            nearPlane_{0.01f},
            farPlane_{100.0f},
            transform_{}
        {
        }

        explicit constexpr Camera(CreateInfo info) noexcept :
            fieldOfView_{info.fieldOfView},
            nearPlane_{info.nearPlane},
            farPlane_{info.farPlane},
            transform_{info.transform}
        {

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

    private:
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
        Float32 nearPlane_;
        Float32 farPlane_;
        Transform transform_;
    };
}