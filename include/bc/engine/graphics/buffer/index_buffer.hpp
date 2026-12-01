#pragma once

#include "glad/glad.h"
#include "bc/core/attributes.hpp"
#include "bc/core/types.hpp"
#include "bc/container/view.hpp"

namespace bc::engine::graphics
{
    class IndexBuffer : public NonCopyable, public NonMovable
    {
    public:
        explicit IndexBuffer(const container::View<UInt32> indices)
        {
            glGenBuffers(1, &handle_);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handle_);
            
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.bytes(), indices.data(), GL_STATIC_DRAW);
        }

        ~IndexBuffer()
        {
            glDeleteBuffers(1, &handle_);
        }

        Void bind() noexcept
        {
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handle_);
        }

    private:
        GLuint handle_;
    };
}