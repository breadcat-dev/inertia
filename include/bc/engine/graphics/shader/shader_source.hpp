#pragma once

#include "bc/core/types.hpp"
#include "bc/file/utility.hpp"
#include "bc/file/binary_reader.hpp"

namespace bc::engine::graphics
{
    class ShaderSource
    {
    public:
        explicit ShaderSource(const String& path)
        {
            file::BinaryReader reader{path};
            container::Buffer<Byte> buffer{reader.read(file::size(path))};
            source_ = String{reinterpret_cast<Character*>(buffer.view().data()), buffer.view().size()};
        }

        [[nodiscard]]
        StringView source() const noexcept
        {
            return source_;
        }

    private:
        String source_;
    };
}