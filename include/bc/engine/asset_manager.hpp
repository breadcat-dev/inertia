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
#include "bc/engine/graphics/material.hpp"
#include "bc/engine/graphics/model.hpp"
#include "bc/engine/graphics/renderer.hpp"
#include "bc/engine/graphics/shader/shader.hpp"
#include "bc/engine/graphics/texture/image.hpp"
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
                    const aiVector3D& uv{mesh->HasTextureCoords(0) ? mesh->mTextureCoords[0][j] : aiVector3D{}};
                    const aiVector3d& normal{mesh->HasNormals() ? mesh->mNormals[j] : aiVector3D{}};

                    vertices.view()[j] = {{vertex.x, vertex.y, vertex.z}, {uv.x, uv.y}, {static_cast<Float32>(normal.x), static_cast<Float32>(normal.y), static_cast<Float32>(normal.z)}};
                }

                container::Buffer<UInt32> indices{mesh->mNumFaces * 3};
                for(Size j = 0; j < mesh->mNumFaces; ++j)
                {
                    const aiFace& face = mesh->mFaces[j];

                    for(Size k = 0; k < face.mNumIndices; ++k)
                       indices.view()[j * 3 + k] = face.mIndices[k];
                }

                parts.view()[i].setMeshHandle(renderer_.meshManager().emplace(vertices.view(), indices.view()));
                
                // ---

                const aiMaterial* material{scene->mMaterials[mesh->mMaterialIndex]};

                experimental::Color diffuseColor{};
                aiColor3D diffuseColorSource{};
                if(material->Get(AI_MATKEY_COLOR_DIFFUSE, diffuseColorSource) == AI_SUCCESS)   
                {
                    diffuseColor.red = diffuseColorSource.r;
                    diffuseColor.green = diffuseColorSource.g;
                    diffuseColor.blue = diffuseColorSource.b;
                }
                else
                    diffuseColor = {1.0f, 1.0f, 1.0f, 1.0f};

                graphics::Image diffuseTexture{};
                aiString diffuseTextureSource{};
                if(material->GetTexture(aiTextureType_DIFFUSE, 0, &diffuseTextureSource) == AI_SUCCESS)
                    diffuseTexture = bc::move(graphics::Image{diffuseTextureSource.data});
                else
                    diffuseTexture = bc::move(graphics::Image{experimental::Color{1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 1.0f}});

                graphics::Material::CreateInfo materialInfo
                {
                    .shaderHandle{shaderHandle},
                    .diffuseColor{diffuseColor},
                    .diffuseTexture{renderer_.textureManager().emplace(bc::move(diffuseTexture))}
                };

                parts.view()[i].setMaterialHandle(renderer_.materialManager().emplace(bc::move(materialInfo)));
            }

            return renderer_.modelManager().emplace(bc::move(parts));
        }

    private:
        graphics::Renderer& renderer_;
    };
}