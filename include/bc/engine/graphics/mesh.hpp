#pragma once

#include <optional>

#include "bc/engine/graphics/buffer/index_buffer.hpp"
#include "bc/engine/graphics/buffer/vertex_buffer.hpp"
#include "bc/engine/graphics/vertex/vertex_array.hpp"
#include "bc/engine/graphics/vertex/vertex_layout.hpp"

namespace bc::engine::graphics
{
    class Mesh
    {
    public:
        explicit constexpr Mesh(const container::View<Vertex> vertices) :
            vertexBuffer_{vertices},
            indexBuffer_{},
            array_{VertexLayout::vertex()},
            vertexCount_{vertices.size()},
            indexCount_{}
        {
        }

        explicit constexpr Mesh(const container::View<Vertex> vertices, const container::View<UInt32> indices) :
            vertexBuffer_{vertices},
            indexBuffer_{indices},
            array_{VertexLayout::vertex()},
            vertexCount_{vertices.size()},
            indexCount_{indices.size()}
        {
        }

        Void bind()
        {
            if(indexBuffer_.has_value())
                indexBuffer_->bind();
            
            array_.bind();
        }

        Size vertexCount() const noexcept
        {
            return vertexCount_;
        }

        Size indexCount() const noexcept
        {
            return indexCount_;
        }

    private:
        VertexBuffer vertexBuffer_;
        std::optional<IndexBuffer> indexBuffer_;
        VertexArray array_;

        Size vertexCount_;
        Size indexCount_;
    };
}