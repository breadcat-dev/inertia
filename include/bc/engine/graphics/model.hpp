#pragma once

#include "bc/container/buffer.hpp"
#include "bc/container/slot_map.hpp"
#include "bc/container/view.hpp"
#include "bc/engine/graphics/material.hpp"
#include "bc/engine/graphics/mesh.hpp"

namespace bc::engine::graphics
{
    struct Part
    {
        container::SlotMap<Mesh>::Handle mesh;
        container::SlotMap<Material>::Handle material;

        explicit constexpr Part() :
            mesh{container::SlotMap<Mesh>::INVALID_HANDLE},
            material{container::SlotMap<Material>::INVALID_HANDLE}
        {
        }

        explicit constexpr Part(container::SlotMap<Mesh>::Handle mesh, container::SlotMap<Material>::Handle material) :
            mesh{mesh},
            material{material}
        {
        }
    };

    // ---

    class Model
    {
    public:
        explicit constexpr Model(container::Buffer<Part> parts) noexcept:
            parts_{bc::move(parts)}
        {
        }

        container::View<Part> parts() noexcept
        {
            return parts_.view();
        }

        container::View<const Part> parts() const noexcept
        {
            return parts_.view();
        }

    private:
        container::Buffer<Part> parts_;
    };
}