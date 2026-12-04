#pragma once

#include "bc/container/buffer.hpp"
#include "bc/core/attributes.hpp"
#include "bc/core/exceptions.hpp"
#include "bc/core/types.hpp"
#include "bc/engine/graphics/shader/shader_source.hpp"
#include "bc/math/vector.hpp"
#include "bc/math/matrix.hpp"
#include "bc/experimental/color.hpp"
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

        ~Shader()
        {
            glDeleteProgram(handle_);
        }

        Void bind() noexcept
        {
            glUseProgram(handle_);
        }

        Void set(const StringView name, const Float32 value)
        {
            glUniform1f(uniformLocation(name), value);
        }

        Void set(const StringView name, const math::Vector3f& value)
        {
            glUniform3f(uniformLocation(name), value.x, value.y, value.z);
        }

        Void set(const StringView name, const experimental::Color& value)
        {
            glUniform4f(uniformLocation(name), value.red, value.green, value.blue, value.alpha);
        }

        Void set(const StringView name, const math::Matrix4f& value)
        {            
            glUniformMatrix4fv(uniformLocation(name), 1, GL_TRUE, value.data());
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

        [[nodiscard]]
        GLint uniformLocation(StringView name) const
        {
            return glGetUniformLocation(handle_, name.data());
        }

        // ---

        GLuint handle_;
    };
}