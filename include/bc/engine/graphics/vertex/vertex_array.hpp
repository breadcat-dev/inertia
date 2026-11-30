#pragma once

#include "bc/core/attributes.hpp"
#include "bc/engine/graphics/vertex/vertex_attribute.hpp"
#include "bc/engine/graphics/vertex/vertex_layout.hpp"
#include "glad/glad.h"

namespace bc::engine::graphics
{
    class VertexArray : public NonCopyable, public NonMovable
    {
    public:
        explicit VertexArray(const VertexLayout& layout)
        {
            glGenVertexArrays(1, &handle_);
            glBindVertexArray(handle_);

            for(Size i = 0; i < layout.attributes.size(); ++i)
            {
                const VertexAttribute& attribute{layout.attributes[i]};

                glVertexAttribPointer(attribute.index, attribute.size, static_cast<GLuint>(attribute.type), attribute.normalized, layout.stride, reinterpret_cast<const char*>(attribute.offset));
                glEnableVertexAttribArray(attribute.index);
            }
        }

        ~VertexArray()
        {
            glDeleteVertexArrays(1, &handle_);
        }

        Void bind() const noexcept
        {
            glBindVertexArray(handle_);
        }

    private:
        GLuint handle_;
    };
}