#pragma once

#include "bc/container/slot_map.hpp"
#include "bc/engine/graphics/shader/shader.hpp"
#include "bc/experimental/color.hpp"

namespace bc::engine::graphics
{
    class Material
    {
    public:
        explicit constexpr Material(container::SlotMap<Shader>::Handle shaderHandle, experimental::Color baseColor) noexcept :
            shaderHandle_{shaderHandle},
            baseColor_{baseColor}
        {
        }

        [[nodiscard]]
        container::SlotMap<Shader>::Handle shaderHandle() const noexcept
        {
            return shaderHandle_;
        }

        [[nodiscard]]
        experimental::Color baseColor() const noexcept
        {
            return baseColor_;
        }

    private:
        container::SlotMap<Shader>::Handle shaderHandle_;
        experimental::Color baseColor_;
    };
}