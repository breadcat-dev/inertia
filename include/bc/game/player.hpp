#pragma once

#include "bc/engine/graphics/camera.hpp"
#include "bc/math/angle.hpp"
#include "bc/math/quaternion.hpp"
#include "bc/math/utility.hpp"
#include "bc/math/vector.hpp"

namespace bc::game
{
    class Player
    {
    public:
        explicit constexpr Player() noexcept :
            sensitivity_{0.1f},
            yaw_{},
            pitch_{}
        {
        }

        explicit constexpr Player(CreateInfo info, Float32 sensitivity) noexcept :
            Camera{info},
            sensitivity_{sensitivity},
            yaw_{},
            pitch_{}
        {
        }

        

    private:
        Float32 sensitivity_;
        Float32 yaw_;
        Float32 pitch_;
    };
}