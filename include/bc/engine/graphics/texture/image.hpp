#pragma once

#include <print>
#include <utility>

#include "bc/container/buffer.hpp"
#include "bc/container/view.hpp"
#include "bc/core/attributes.hpp"
#include "bc/core/types.hpp"
#include "bc/experimental/color.hpp"
#include "bc/math/vector.hpp"
#include "bc/memory/allocation.hpp"
#include "bc/memory/utility.hpp"
#include "stb/stb_image.h"

namespace bc::engine::graphics
{
    class Image : public NonCopyable
    {
    public:
        explicit constexpr Image() :
            pixels_{},
            size_{}
        {
        }

        explicit Image(StringView path)
        {
            std::println("{}", path);

            stbi_set_flip_vertically_on_load(true);

            int width{};
            int height{};
            int colorChannels{};

            pixels_ = {stbi_load(path.data(), &width, &height, &colorChannels, 4), static_cast<Size>(width) * static_cast<Size>(height) * 4};
            if(!pixels_.data())
                throw RuntimeError("Failed to load texture: {}", stbi_failure_reason());

            size_ = {static_cast<Float32>(width), static_cast<Float32>(height)};
        }

        explicit Image(experimental::Color color, math::Vector2f size) :
            size_{size}
        {
            const Size pixels{static_cast<Size>(size.x) * static_cast<Size>(size.y)};
            const Size bytes{pixels * 4};

            pixels_ = {static_cast<stbi_uc*>(memory::allocate(bytes)), bytes};
            if(!pixels_.data())
                throw RuntimeError("Failed to load texture");
            
            container::Buffer<stbi_uc> pixel{4};
            pixel.view()[0] = static_cast<stbi_uc>(color.red * 255.0f);
            pixel.view()[1] = static_cast<stbi_uc>(color.green * 255.0f);
            pixel.view()[2] = static_cast<stbi_uc>(color.blue * 255.0f);
            pixel.view()[3] = static_cast<stbi_uc>(color.alpha * 255.0f);

            for(Size i = 0; i < pixels; ++i)
                memory::copy(pixel.view().data(), pixels_.data() + i * 4, 4);
        }

        ~Image()
        {
            stbi_image_free(pixels_.data());
        }

        Image(Image&& other) noexcept :
            pixels_{std::exchange(other.pixels_, {})},
            size_{std::exchange(other.size_, {})}
        {
        }

        Image& operator=(Image&& other) noexcept
        {
            if(this == &other)
                return *this;

            stbi_image_free(pixels_.data());

            pixels_ = std::exchange(other.pixels_, {});
            size_ = std::exchange(other.size_, {});

            return *this;
        }

        container::View<stbi_uc> pixels() noexcept
        {
            return pixels_;
        }

        const container::View<stbi_uc> pixels() const noexcept
        {
            return pixels_;
        }

        math::Vector2f size() const noexcept
        {
            return size_;
        }

    private:
        container::View<stbi_uc> pixels_;
        math::Vector2f size_;
    };
}