#pragma once

#include <concepts>

#include "bc/engine/platform/window.hpp"
#include "bc/engine/graphics/renderer.hpp"

namespace bc::engine
{
    template<typename Type>
    concept Flag = std::same_as<Type, platform::Window::Flag>
                || std::same_as<Type, graphics::Renderer::Flag>;

    template<Flag Type>
    [[nodiscard]]
    constexpr Type operator|(Type lhs, Type rhs) noexcept
    {
        return set_flag(lhs, rhs);
    }
}