#pragma once

#include "bc/core/attributes.hpp"
#include "glad/glad.h"
#include "bc/container/view.hpp"
#include "bc/engine/graphics/vertex/vertex.hpp"

namespace bc::engine::graphics
{
    class VertexBuffer : public NonCopyable, public NonMovable
    {
    public:
        explicit VertexBuffer(const container::View<Vertex> data)
        {
            glGenBuffers(1, &handle_);
            glBindBuffer(GL_ARRAY_BUFFER, handle_);
            
            glBufferData(GL_ARRAY_BUFFER, data.bytes(), data.data(), GL_STATIC_DRAW);
        }

        ~VertexBuffer()
        {
            glDeleteBuffers(1, &handle_);
        }

        Void bind() const noexcept
        {
            glBindBuffer(GL_ARRAY_BUFFER, handle_);
        }

    private:
        GLuint handle_;
    };
}