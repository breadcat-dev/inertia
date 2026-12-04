#pragma once

#include "bc/core/exceptions.hpp"
#include "bc/core/types.hpp"
#include "bc/engine/graphics/shader/shader.hpp"
#include "stb/stb_image.h"

namespace bc::engine::graphics
{
    class Texture
    {
    public:
        explicit Texture(StringView path)
        {
            stbi_set_flip_vertically_on_load(true);

            int width{};
            int height{};
            int colorChannels{};

            stbi_uc* pixels{stbi_load(path.data(), &width, &height, &colorChannels, 4)};
            if(!pixels)
                throw RuntimeError("Failed to load texture: {}", stbi_failure_reason());

            // ---

            glGenTextures(1, &handle_);
            glBindTexture(GL_TEXTURE_2D, handle_);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
            glGenerateMipmap(GL_TEXTURE_2D);

            // ---

            stbi_image_free(pixels);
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