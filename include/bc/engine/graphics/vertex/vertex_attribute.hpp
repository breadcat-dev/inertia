#pragma once

#include "bc/core/types.hpp"
#include "glad/glad.h"

namespace bc::engine::graphics
{
    struct VertexAttribute
    {
        enum class Type : GLuint
        {
            Float32 = GL_FLOAT,
            Int32 = GL_INT,
            UInt32 = GL_UNSIGNED_INT
        };

        UInt32 index;
        Int32 size;
        Type type;
        Boolean normalized;
        UInt32 offset;
    };
}