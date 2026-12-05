#pragma once

#include "bc/container/slot_map.hpp"
#include "bc/core/utility.hpp"
#include "bc/engine/graphics/camera.hpp"
#include "bc/engine/graphics/instance.hpp"

namespace bc::engine::graphics
{
    class Scene
    {
    public:
        friend class Renderer;

        // ---

        explicit constexpr Scene(Camera& camera) :
            camera_{&camera},
            instances_{}
        {
        }

        Void setCamera(Camera& camera)
        {
            camera_ = &camera;
        }

        Camera& camera() noexcept
        {
            return *camera_;
        }

        const Camera& camera() const noexcept
        {
            return *camera_;
        }

        template<typename... Arguments>
        container::SlotMap<Instance>::Handle emplace(Arguments&&... arguments)
        {
            return instances_.emplace(bc::forward<Arguments>(arguments)...);
        }

        [[nodiscard]]
        Instance& get(container::SlotMap<Instance>::Handle handle)
        {
            return instances_.get(handle);
        }

    private:
        container::SlotMap<Instance>& instances() noexcept
        {
            return instances_;
        }

        Camera* camera_;
        container::SlotMap<Instance> instances_;
    };
}

/*
LIGHTING MANAGER

---

ambient light
ambient strength


*/