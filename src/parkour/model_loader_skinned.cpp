#include <assimp/material.h>
#include <assimp/postprocess.h>

#include "parkour/assimp2glm.hpp"
#include "parkour/basic_types.hpp"
#include "parkour/model_loader.hpp"
#include "parkour/skeleton.hpp"
#include "parkour/render/rigged_model.hpp"

#include <iostream>

RiggedModel &ModelLoader::loadSkinnedModel(std::string const &path, const std::string &name)
{
    Assimp::Importer importer;
    importer.SetPropertyBool(AI_CONFIG_PP_PTV_KEEP_HIERARCHY, true);
    const aiScene *scene =
        importer.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_TransformUVCoords |
                                    aiProcess_FlipUVs | aiProcess_CalcTangentSpace);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
    {
        std::cout << "ERROR::ASSIMP:: " << importer.GetErrorString() << std::endl;
        return m_resources->riggedModels[name];
    }

    std::vector<Mesh<RiggedVertex>> meshes;
    m_resources->skeletons[name] = Skeleton{.name = name};

    processSkinnedNode(scene->mRootNode, scene, meshes, &m_resources->skeletons[name]);
    return m_resources->riggedModels[name] = RiggedModel(meshes, &m_resources->skeletons[name]);
}

void ModelLoader::processSkinnedNode(aiNode *node, const aiScene *scene,
                                     std::vector<Mesh<RiggedVertex>> &meshes, Skeleton *skeleton)
{
    for (unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
        meshes.emplace_back(processSkinnedMesh(mesh, scene, skeleton));
    }
    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        processSkinnedNode(node->mChildren[i], scene, meshes, skeleton);
    }
}

Mesh<RiggedVertex> ModelLoader::processSkinnedMesh(aiMesh *mesh, const aiScene *scene, Skeleton *skeleton)
{
    std::vector<RiggedVertex> vertices;
    std::vector<unsigned int> indices;

    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {

        RiggedVertex vertex;
        SetVertexBoneDataToDefault(vertex);

        vertex.Position = assimp2glm::vec3(mesh->mVertices[i]);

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

    ExtractBoneWeightForVertices(vertices, skeleton, mesh, scene);

    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        aiFace face = mesh->mFaces[i];

        for (unsigned int j = 0; j < face.mNumIndices; j++)
            indices.push_back(face.mIndices[j]);
    }

    glm::vec4 baseColor_;
    std::shared_ptr<Material> material = loadMaterials(mesh, scene, baseColor_, skeleton->name);

    return Mesh<RiggedVertex>(std::move(vertices), std::move(indices), material, baseColor_);
}

void ModelLoader::SetVertexBoneDataToDefault(RiggedVertex &vertex)
{
    for (int i = 0; i < MAX_BONE_WEIGHTS; i++)
    {
        vertex.m_BoneIDs[i] = -1;
        vertex.m_Weights[i] = 0.0f;
    }
}

void ModelLoader::SetVertexBoneData(RiggedVertex &vertex, int boneID, float weight)
{
    for (int i = 0; i < MAX_BONE_WEIGHTS; ++i)
    {
        if (vertex.m_BoneIDs[i] < 0)
        {
            vertex.m_Weights[i] = weight;
            vertex.m_BoneIDs[i] = boneID;
            break;
        }
    }
}
void ModelLoader::ExtractBoneWeightForVertices(std::vector<RiggedVertex> &vertices, Skeleton *skeleton,
                                               aiMesh *mesh, const aiScene *scene)
{

    auto &colliders = skeleton->bindColliders;
    auto &pcolliders = skeleton->posedColliders;
    colliders.reserve(colliders.size() + mesh->mNumBones);
    pcolliders.reserve(colliders.size());
    for (int boneIndex = 0; boneIndex < mesh->mNumBones; ++boneIndex)
    {
        int boneID = -1;
        std::string boneName = mesh->mBones[boneIndex]->mName.C_Str();
        if (skeleton->boneInfoMap.find(boneName) == skeleton->boneInfoMap.end())
        {
            BoneInfo newBoneInfo;
            newBoneInfo.id = skeleton->boneCounter;
            newBoneInfo.offset = assimp2glm::mat4(mesh->mBones[boneIndex]->mOffsetMatrix);
            skeleton->boneInfoMap[boneName] = newBoneInfo;
            boneID = skeleton->boneCounter;
            skeleton->boneCounter++;
        }
        else
        {
            boneID = skeleton->boneInfoMap[boneName].id;
        }
        assert(boneID != -1);
        auto weights = mesh->mBones[boneIndex]->mWeights;
        int numWeights = mesh->mBones[boneIndex]->mNumWeights;

        Hitbox box;
        for (int weightIndex = 0; weightIndex < numWeights; ++weightIndex)
        {
            int vertexId = weights[weightIndex].mVertexId;
            float weight = weights[weightIndex].mWeight;
            assert(vertexId <= vertices.size());
            SetVertexBoneData(vertices[vertexId], boneID, weight);
            if (weight < 0.5f)
                continue;
            box.Min = glm::min(box.Min, vertices[vertexId].Position);
            box.Max = glm::max(box.Max, vertices[vertexId].Position);
        }
        colliders.emplace_back(box.getMesh());
        pcolliders.emplace_back(box.getMesh());
    }
}
