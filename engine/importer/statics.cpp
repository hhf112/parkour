#include <assimp/material.h>
#include <assimp/postprocess.h>

#include "assimp/Importer.hpp"
#include "engine/assimp2glm.hpp"
#include "engine/basic_types.hpp"
#include "engine/importer/importer.hpp"
#include "engine/3d/model.hpp"
#include "engine/shader.hpp"

#include <iostream>

namespace pkr
{
StaticModel &AssimpImporter::loadStaticModel(std::string const &path, RID id)
{
    curDir = path.substr(0, path.find_last_of('/')) + '/';
    Assimp::Importer importer;
    importer.SetPropertyBool(AI_CONFIG_PP_PTV_KEEP_HIERARCHY, true);
    const aiScene *scene =
        importer.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_TransformUVCoords |
                                    aiProcess_FlipUVs | aiProcess_CalcTangentSpace);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
    {
        std::cout << "ERROR::ASSIMP:: " << importer.GetErrorString() << std::endl;
        return prims_->statics[id];
    }

    std::vector<Mesh<pkr::StaticVertex> *> meshes;
    processStaticNode(scene->mRootNode, scene, glm::mat4(1.0), prims_->statics[id]);

    curDir = "";
    return prims_->statics[id];
}

void AssimpImporter::processStaticNode(aiNode *node, const aiScene *scene, const glm::mat4 &parentTransform,
                                    StaticModel &model)
{
    glm::mat4 currentTransform = parentTransform * assimp2glm::mat4(node->mTransformation);
    for (unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
        model.meshes.emplace_back(processStaticMesh(mesh, scene, currentTransform, model));
    }
    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        processStaticNode(node->mChildren[i], scene, currentTransform, model);
    }
}

Mesh<pkr::StaticVertex> AssimpImporter::processStaticMesh(aiMesh *mesh, const aiScene *scene, const glm::mat4 &transform,
                                                       StaticModel &model)
{
    std::vector<pkr::StaticVertex> vertices;
    std::vector<unsigned int> indices;

    pkr::StaticVertex vertex;
    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {
        vertex.Position = transform * glm::vec4(assimp2glm::vec3(mesh->mVertices[i]), 1.0f);

        // post transform
        model.bounds.Min = glm::min(model.bounds.Min, vertex.Position);
        model.bounds.Max = glm::min(model.bounds.Max, vertex.Position);

        // colors
        if (mesh->HasVertexColors(0))
        {
            vertex.Color = assimp2glm::vec4(mesh->mColors[0][i]);
        }

        // normals
        if (mesh->HasNormals())
            vertex.Normal = assimp2glm::vec3(mesh->mNormals[i]);

        if (mesh->HasTextureCoords(0))
        {
            glm::vec2 vec;
            vertex.TexCoords = assimp2glm::vec3(mesh->mTextureCoords[0][i]);
        }

        if (mesh->HasTangentsAndBitangents())
        {
            // tangent
            vertex.Tangent = assimp2glm::vec3(mesh->mTangents[i]);
            // bitangent
            vertex.Bitangent = assimp2glm::vec3(mesh->mBitangents[i]);
        }

        vertices.push_back(std::move(vertex));
    }

    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        aiFace face = mesh->mFaces[i];

        for (unsigned int j = 0; j < face.mNumIndices; j++)
            indices.push_back(face.mIndices[j]);
    }

    glm::vec4 baseColor_;
    std::shared_ptr<pkr::Material> material = loadMaterials(mesh, scene, baseColor_, model.name);
    return Mesh(std::move(vertices), std::move(indices), GL_STATIC_DRAW, material, baseColor_);
}
} // namespace pkr
