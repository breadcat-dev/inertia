#pragma once

#include "bc/container/buffer.hpp"
#include "bc/core/attributes.hpp"
#include "bc/core/exceptions.hpp"
#include "bc/core/types.hpp"
#include "bc/engine/graphics/shader/shader_source.hpp"
#include "glad/glad.h"

namespace bc::engine::graphics
{
    class Shader : public NonCopyable, public NonMovable
    {
    public:
        explicit Shader(const ShaderSource& vertexSource, const ShaderSource& fragmentSource)
        {
            GLuint vertex{glCreateShader(GL_VERTEX_SHADER)};
            compileShader(vertex, vertexSource.source());

            GLuint fragment{glCreateShader(GL_FRAGMENT_SHADER)};
            compileShader(fragment, fragmentSource.source());

            handle_ = {glCreateProgram()};
            glAttachShader(handle_, vertex);
            glAttachShader(handle_, fragment);
            glLinkProgram(handle_);

            GLint success{};
            container::Buffer<Character> buffer{512};
            glGetProgramiv(handle_, GL_LINK_STATUS, &success);

            if(!success)
            {
                glGetProgramInfoLog(handle_, 512, Null, buffer.view().data());
                
                StringView log{buffer.view().data(), buffer.view().size()};
                throw RuntimeError("Failed to link shaders:\n{}", log);
            }

            glDeleteShader(vertex);
            glDeleteShader(fragment);
        }   

        Void bind() const noexcept
        {
            glUseProgram(handle_);
        }

    private:
        Void compileShader(const GLuint handle, const StringView source)
        {
            const char* sourceData{source.data()};
            glShaderSource(handle, 1, &sourceData, Null);
            glCompileShader(handle);

            GLint success{};
            container::Buffer<Character> buffer{512};
            glGetShaderiv(handle, GL_COMPILE_STATUS, &success);

            if(!success)
            {
                glGetShaderInfoLog(handle, 512, Null, buffer.view().data());
                
                StringView log{buffer.view().data(), buffer.view().size()};
                throw RuntimeError("Failed to compile shader:\n{}", log);
            }
        }

        // ---

        GLuint handle_;
    };
}