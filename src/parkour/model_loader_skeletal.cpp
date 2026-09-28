#include <assimp/material.h>
#include <assimp/postprocess.h>

#include "parkour/assimp2glm.hpp"
#include "parkour/basic_types.hpp"
#include "parkour/model.hpp"
#include "parkour/model_loader.hpp"

#include <iostream>

Model &ModelLoader::loadSkeletalModel(std::string const &path, const std::string &name)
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
        return m_resources->models[name];
    }

    std::vector<Mesh<SkeletalVert> *> meshes;
    processSkeletalNode(scene->mRootNode, scene, glm::mat4(1.0), m_resources->models[name]);

    curDir = "";
    m_resources->models[name].name = name;
    return m_resources->models[name];
}

void ModelLoader::processSkeletalNode(aiNode *node, const aiScene *scene, const glm::mat4 &parentTransform,
                                      Model &model)
{
    glm::mat4 currentTransform = parentTransform * assimp2glm::mat4(node->mTransformation);
    for (unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
        model.Meshes.emplace_back(processSkeletalMesh(mesh, scene, currentTransform, model));
    }
    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        processSkeletalNode(node->mChildren[i], scene, currentTransform, model);
    }
}

Mesh<SkeletalVert> ModelLoader::processSkeletalMesh(aiMesh *mesh, const aiScene *scene, const glm::mat4 &transform,
                                                    Model &model)
{
    std::vector<SkeletalVert> vertices;
    std::vector<unsigned int> indices;

    SkeletalVert vertex;
    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {
        vertex.Position = transform * glm::vec4(assimp2glm::vec3(mesh->mVertices[i]), 1.0f);

        // post transform
        model.Bounds.Min = glm::min(model.Bounds.Min, vertex.Position);
        model.Bounds.Max = glm::min(model.Bounds.Max, vertex.Position);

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
    std::shared_ptr<Material> material = loadMaterials(mesh, scene, baseColor_, model.name);
    return Mesh(vertices, indices, material, baseColor_);
}
