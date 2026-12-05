#pragma once

#include "bc/container/vector.hpp"
#include "bc/engine/graphics/vertex/vertex.hpp"
#include "bc/engine/graphics/vertex/vertex_attribute.hpp"

namespace bc::engine::graphics
{
    struct VertexLayout
    {
        container::Vector<VertexAttribute> attributes;
        Size stride;

        [[nodiscard]]
        static constexpr VertexLayout vertex() noexcept
        {
            return
            {
                .attributes =
                {
                    VertexAttribute
                    {
                        .index = 0,
                        .size = 3,
                        .type = VertexAttribute::Type::Float32,
                        .normalized = false,
                        .offset = offsetof(Vertex, position)
                    },
                    VertexAttribute
                    {
                        .index = 1,
                        .size = 2,
                        .type = VertexAttribute::Type::Float32,
                        .normalized = false,
                        .offset = offsetof(Vertex, uv)
                    },
                    VertexAttribute
                    {
                        .index = 2,
                        .size = 3,
                        .type = VertexAttribute::Type::Float32,
                        .normalized = false,
                        .offset = offsetof(Vertex, normal)
                    }
                },

                .stride = sizeof(Vertex)
            };
        }
    };
}