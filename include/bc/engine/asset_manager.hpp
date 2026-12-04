#pragma once

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <assimp/material.h>
#include <assimp/mesh.h>
#include <assimp/types.h>
#include <assimp/vector3.h>
#include <filesystem>

#include "bc/container/buffer.hpp"
#include "bc/container/slot_map.hpp"
#include "bc/container/view.hpp"
#include "bc/core/types.hpp"
#include "bc/core/utility.hpp"
#include "bc/engine/graphics/model.hpp"
#include "bc/engine/graphics/renderer.hpp"
#include "bc/engine/graphics/shader/shader.hpp"
#include "bc/engine/graphics/vertex/vertex.hpp"
#include "bc/experimental/color.hpp"

namespace bc::engine
{
    class AssetManager // OPTIMIZE (REGISTRY)
    {
    public:
        explicit constexpr AssetManager(graphics::Renderer& renderer) :
            renderer_{renderer}
        {
        }

        container::SlotMap<graphics::Shader>::Handle loadShader(StringView path)
        {
            engine::graphics::ShaderSource vertex{std::filesystem::path{path} / "vertex.glsl"};
            engine::graphics::ShaderSource fragment{std::filesystem::path{path} / "fragment.glsl"};

            return renderer_.shaderManager().emplace(vertex, fragment);
        }

        container::SlotMap<graphics::Model>::Handle loadModel(StringView path, container::SlotMap<graphics::Shader>::Handle shaderHandle)
        {
            Assimp::Importer importer{};
            const aiScene* scene = importer.ReadFile(path.data(), aiProcess_Triangulate | aiProcess_GenSmoothNormals);

            if(!scene)
                throw RuntimeError("Failed to load model: {}", importer.GetErrorString());

            // ---

            container::Buffer<graphics::Part> parts{scene->mNumMeshes};
            for(Size i = 0; i < scene->mNumMeshes; ++i)
            {
                const aiMesh* mesh{scene->mMeshes[i]};

                container::Buffer<graphics::Vertex> vertices{mesh->mNumVertices};
                for(Size j = 0; j < mesh->mNumVertices; ++j)
                {
                    const aiVector3D& vertex{mesh->mVertices[j]};
                    vertices.view()[j] = {{vertex.x, vertex.y, vertex.z}, {}};
                }

                container::Buffer<UInt32> indices{mesh->mNumFaces * 3};
                for(Size j = 0; j < mesh->mNumFaces; ++j)
                {
                    const aiFace& face = mesh->mFaces[j];

                    for(Size k = 0; k < face.mNumIndices; ++k)
                       indices.view()[j * 3 + k] = face.mIndices[k];
                }

                parts.view()[i].mesh = renderer_.meshManager().emplace(vertices.view(), indices.view());
                
                // ---

                const aiMaterial* material{scene->mMaterials[mesh->mMaterialIndex]};
                
                experimental::Color diffuse{1.0f, 1.0f, 1.0f, 1.0f};

                aiColor3D diffuseSource{};

                if(material->Get(AI_MATKEY_COLOR_DIFFUSE, diffuseSource) == AI_SUCCESS)   
                {
                    diffuse.red = diffuseSource.r;
                    diffuse.green = diffuseSource.g;
                    diffuse.blue = diffuseSource.b;
                }

                parts.view()[i].material = renderer_.materialManager().emplace(shaderHandle, diffuse);
            }

            return renderer_.modelManager().emplace(bc::move(parts));
        }

    private:
        graphics::Renderer& renderer_;
    };
}