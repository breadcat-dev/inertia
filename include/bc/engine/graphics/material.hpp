#pragma once

#include "bc/container/slot_map.hpp"
#include "bc/engine/graphics/shader/shader.hpp"
#include "bc/engine/graphics/texture/texture.hpp"
#include "bc/experimental/color.hpp"

namespace bc::engine::graphics
{
    class Material
    {
    public:
        struct CreateInfo
        {
            container::SlotMap<Shader>::Handle shaderHandle;

            experimental::Color diffuseColor;

            container::SlotMap<Texture>::Handle diffuseTexture;
        };

        // ---

        explicit constexpr Material(const CreateInfo info) noexcept :
            shaderHandle_{bc::move(info.shaderHandle)},
            diffuseColor_{bc::move(info.diffuseColor)},
            diffuseTexture_{bc::move(info.diffuseTexture)}
        {
        }

        [[nodiscard]]
        container::SlotMap<Shader>::Handle shaderHandle() const noexcept
        {
            return shaderHandle_;
        }

        [[nodiscard]]
        experimental::Color diffuseColor() const noexcept
        {
            return diffuseColor_;
        }

        [[nodiscard]]
        container::SlotMap<Texture>::Handle diffuseTextureHandle() const noexcept
        {
            return diffuseTexture_;
        }

    private:
        container::SlotMap<Shader>::Handle shaderHandle_;

        experimental::Color diffuseColor_;

        container::SlotMap<Texture>::Handle diffuseTexture_;
    };
}