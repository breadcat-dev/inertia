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
        explicit VertexBuffer(const container::View<Vertex> vertices)
        {
            glGenBuffers(1, &handle_);
            glBindBuffer(GL_ARRAY_BUFFER, handle_);
            
            glBufferData(GL_ARRAY_BUFFER, vertices.bytes(), vertices.data(), GL_STATIC_DRAW);
        }

        ~VertexBuffer()
        {
            glDeleteBuffers(1, &handle_);
        }

        Void bind() noexcept
        {
            glBindBuffer(GL_ARRAY_BUFFER, handle_);
        }

    private:
        GLuint handle_;
    };
}