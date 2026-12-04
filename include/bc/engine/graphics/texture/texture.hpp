#pragma once

#include "bc/core/attributes.hpp"
#include "bc/core/types.hpp"
#include "bc/engine/graphics/shader/shader.hpp"
#include "bc/engine/graphics/texture/image.hpp"
#include "bc/math/vector.hpp"
#include "stb/stb_image.h"

namespace bc::engine::graphics
{
    class Texture : public NonCopyable
    {
    public:
        explicit Texture(Image image)
        {
            glGenTextures(1, &handle_);
            glBindTexture(GL_TEXTURE_2D, handle_);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            math::Vector2f size{image.size()};
            Size width{static_cast<Size>(size.x)};
            Size height{static_cast<Size>(size.y)};

            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image.pixels().data());
            glGenerateMipmap(GL_TEXTURE_2D);
        }

        ~Texture()
        {
            glDeleteTextures(1, &handle_);
        }

        Void bind(UInt8 layer) noexcept
        {
            glActiveTexture(GL_TEXTURE0 + layer);
            glBindTexture(GL_TEXTURE_2D, handle_);
        }

    private:
        GLuint handle_;
    };
}