#pragma once

#include "bc/core/exceptions.hpp"
#include "bc/engine/graphics/material.hpp"
#include "bc/experimental/color.hpp"
#include "tinyobjloader/tiny_obj_loader.h"
#include "bc/container/slot_map.hpp"
#include "bc/container/vector.hpp"
#include "bc/container/view.hpp"
#include "bc/core/types.hpp"
#include "bc/engine/application.hpp"
#include "bc/engine/graphics/mesh.hpp"
#include "bc/engine/graphics/renderer.hpp"
#include "bc/engine/graphics/shader/shader.hpp"
#include "bc/engine/graphics/shader/shader_source.hpp"
#include "bc/engine/graphics/vertex/vertex.hpp"
#include "bc/engine/platform/input.hpp"
#include "bc/log/logger.hpp"
#include "bc/time/types.hpp"
#include "bc/time/utility.hpp"

namespace bc::test
{
    class Test : public engine::Application
    {
    public:
        explicit constexpr Test() :
            logger_{log::Logger::console("Test")},
            meshHandle_{container::SlotMap<engine::graphics::Mesh>::INVALID_HANDLE},
            materialHandle_{container::SlotMap<engine::graphics::Material>::INVALID_HANDLE}
        {
        }

        Void onInitialize(engine::Context& context) override
        {
            context.renderer.setClearColor({0.1f, 0.1f, 0.1f, 1.0f});

            // ---

            tinyobj::ObjReader reader{};
            tinyobj::ObjReaderConfig config{};
            config.triangulate = true;

            if(!reader.ParseFromFile("assets/meshes/ak47.obj", config))
                throw RuntimeError("Failed to parse mesh");

            std::vector<engine::graphics::Vertex> vertices{};
            for(Size i = 0; i < reader.GetAttrib().vertices.size(); i += 3)
                vertices.push_back({{reader.GetAttrib().vertices[i], reader.GetAttrib().vertices[i + 1], reader.GetAttrib().vertices[i + 2]}, {}});

            std::vector<UInt32> indices{};
            for(const tinyobj::shape_t& shape : reader.GetShapes())
                for (const tinyobj::index_t& index : shape.mesh.indices)
                    indices.push_back(static_cast<UInt32>(index.vertex_index));

            container::View<engine::graphics::Vertex> vertexView{vertices.data(), vertices.size()};
            container::View<UInt32> indexView{indices.data(), indices.size()};

            meshHandle_ = context.renderer.meshManager().emplace(vertexView, indexView);

            // ---

            engine::graphics::ShaderSource vertex{"assets/shaders/basic/vertex.glsl"};
            engine::graphics::ShaderSource fragment{"assets/shaders/basic/fragment.glsl"};
            container::SlotMap<engine::graphics::Shader>::Handle shaderHandle{context.renderer.shaderManager().emplace(vertex, fragment)};

            materialHandle_ = context.renderer.materialManager().emplace(shaderHandle, experimental::Color{1.0f, 0.0f, 0.0f, 1.0f});

            // ---

            context.window.show();
        }

        Void onUpdate(engine::Context& context, time::SteadyDuration deltaTime) override
        {
            if(context.input.key(engine::platform::Input::Key::ESCAPE) == engine::platform::Input::State::DOWN)
                context.window.requestClose();

            if(frametimes_.size() < 1000)
                frametimes_.push_back(time::toNanoseconds(deltaTime));
        }

        Void onRender(engine::Context& context) override
        {
            context.renderer.render(meshHandle_, materialHandle_);
        }

        Void onShutdown(engine::Context& context) override
        {
            Size averageFrametime{};
            for(time::Nanoseconds frametime : frametimes_)
                averageFrametime += time::toCount(frametime);
            averageFrametime /= frametimes_.size();

            Size averageFramerate = time::toCount(time::toNanoseconds(time::Seconds{1})) / averageFrametime;
            logger_.debug("Average FPS: <{}>.", averageFramerate);
        }

    private:
        log::Logger logger_;

        container::Vector<time::Nanoseconds> frametimes_;

        container::SlotMap<engine::graphics::Mesh>::Handle meshHandle_;
        container::SlotMap<engine::graphics::Material>::Handle materialHandle_;
    };
}