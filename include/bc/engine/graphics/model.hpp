#pragma once

#include "bc/container/buffer.hpp"
#include "bc/container/slot_map.hpp"
#include "bc/container/view.hpp"
#include "bc/engine/graphics/material.hpp"
#include "bc/engine/graphics/mesh.hpp"

namespace bc::engine::graphics
{
    class Part
    {
    public:
        explicit constexpr Part() :
            meshHandle_{container::SlotMap<Mesh>::Handle::invalid()},
            materialHandle_{container::SlotMap<Material>::Handle::invalid()}
        {
        }

        explicit constexpr Part(container::SlotMap<Mesh>::Handle mesh, container::SlotMap<Material>::Handle material) :
            meshHandle_{mesh},
            materialHandle_{material}
        {
        }

        Void setMeshHandle(container::SlotMap<Mesh>::Handle meshHandle) noexcept
        {
            meshHandle_ = bc::move(meshHandle);
        }

        Void setMaterialHandle(container::SlotMap<Material>::Handle materialHandle) noexcept
        {
            materialHandle_ = bc::move(materialHandle);
        }

        container::SlotMap<Mesh>::Handle meshHandle() const noexcept
        {
            return meshHandle_;
        }

        container::SlotMap<Material>::Handle materialHandle() const noexcept
        {
            return materialHandle_;
        }

    private:
        container::SlotMap<Mesh>::Handle meshHandle_;
        container::SlotMap<Material>::Handle materialHandle_;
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