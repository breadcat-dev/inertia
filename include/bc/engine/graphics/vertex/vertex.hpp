#pragma once

#include "bc/math/vector.hpp"

namespace bc::engine::graphics
{
    struct Vertex
    {
        math::Vector3f position;
        math::Vector2f uv;
        math::Vector3f normal;
    };
}