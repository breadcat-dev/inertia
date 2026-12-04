#pragma once

#include "bc/container/slot_map.hpp"
#include "bc/core/utility.hpp"
#include "bc/engine/graphics/model.hpp"
#include "bc/engine/graphics/transform.hpp"

namespace bc::engine::graphics
{
    class Instance
    {
    public:
        explicit constexpr Instance() noexcept :
            modelHandle_{container::SlotMap<Model>::Handle::invalid()},
            transform_{}
        {
        }

        explicit constexpr Instance(container::SlotMap<Model>::Handle modelHandle) noexcept :
            modelHandle_{modelHandle},
            transform_{}
        {
        }

        explicit constexpr Instance(container::SlotMap<Model>::Handle modelHandle, Transform transform) noexcept :
            modelHandle_{modelHandle},
            transform_{bc::move(transform)}
        {
        }

        Void setModelHandle(const container::SlotMap<Model>::Handle modelHandle) noexcept 
        {
            modelHandle_ = bc::move(modelHandle);
        }

        [[nodiscard]]
        Transform& transform() noexcept
        {
            return transform_;
        }      
        
        [[nodiscard]]
        const Transform& transform() const noexcept
        {
            return transform_;
        }     
        
        [[nodiscard]]
        container::SlotMap<Model>::Handle modelHandle() const noexcept
        {
            return modelHandle_;
        }

    private:
        container::SlotMap<Model>::Handle modelHandle_;
        Transform transform_;
    };
}