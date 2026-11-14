#include <assimp/material.h>
#include <assimp/postprocess.h>

#include "assimp/Importer.hpp"
#include "engine/animation/rig.hpp"
#include "engine/basic_types.hpp"
#include "engine/3d/model.hpp"
#include "engine/shader.hpp"
#include "engine/importer/importer.hpp"
#include "engine/assimp2glm.hpp"

#include <iostream>

namespace pkr
{
RiggedModel &AssimpImporter::loadRiggedModel(std::string const &path, RID id)
{
    Assimp::Importer importer;
    importer.SetPropertyBool(AI_CONFIG_PP_PTV_KEEP_HIERARCHY, true);
    const aiScene *scene =
        importer.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_TransformUVCoords |
                                    aiProcess_FlipUVs | aiProcess_CalcTangentSpace);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
    {
        std::cout << "ERROR::ASSIMP:: " << importer.GetErrorString() << std::endl;
        return prims_->rigged[id];
    }

    std::vector<Mesh<pkr::RiggedVertex>> meshes;
    prims_->rigs[id] = Rig{.id = id};

    processRiggedNode(scene->mRootNode, scene, meshes, &prims_->rigs[id]);
    return prims_->rigged[id] = RiggedModel(meshes, &prims_->rigs[id]);
}

void AssimpImporter::processRiggedNode(aiNode *node, const aiScene *scene, std::vector<Mesh<pkr::RiggedVertex>> &meshes,
                                 Rig *skeleton)
{
    for (unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
        meshes.emplace_back(processRiggedMesh(mesh, scene, skeleton));
    }
    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        processRiggedNode(node->mChildren[i], scene, meshes, skeleton);
    }
}

Mesh<pkr::RiggedVertex> AssimpImporter::processRiggedMesh(aiMesh *mesh, const aiScene *scene, Rig *skeleton)
{
    std::vector<pkr::RiggedVertex> vertices;
    std::vector<unsigned int> indices;

    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {

        pkr::RiggedVertex vertex;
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
    std::shared_ptr<pkr::Material> material = loadMaterials(mesh, scene, baseColor_, skeleton->id);

    return Mesh<pkr::RiggedVertex>(std::move(vertices), std::move(indices), GL_STATIC_DRAW, material, baseColor_);
}

void AssimpImporter::SetVertexBoneDataToDefault(pkr::RiggedVertex &vertex)
{
    for (int i = 0; i < MAX_BONE_WEIGHTS; i++)
    {
        vertex.m_BoneIDs[i] = -1;
        vertex.m_Weights[i] = 0.0f;
    }
}

void AssimpImporter::SetVertexBoneData(pkr::RiggedVertex &vertex, int boneID, float weight)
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
void AssimpImporter::ExtractBoneWeightForVertices(std::vector<pkr::RiggedVertex> &vertices, Rig *skeleton, aiMesh *mesh,
                                            const aiScene *scene)
{

    auto &colliders = skeleton->bind_vhb;
    auto &pcolliders = skeleton->posed_vhb;
    colliders.reserve(colliders.size() + mesh->mNumBones);
    pcolliders.reserve(colliders.size());
    for (int boneIndex = 0; boneIndex < mesh->mNumBones; ++boneIndex)
    {
        int boneID = -1;
        std::string boneName = mesh->mBones[boneIndex]->mName.C_Str();
        if (skeleton->boneData.find(boneName) == skeleton->boneData.end())
        {
            pkr::BoneInfo newBoneInfo;
            newBoneInfo.id = skeleton->bone_cnt;
            newBoneInfo.offset = assimp2glm::mat4(mesh->mBones[boneIndex]->mOffsetMatrix);
            skeleton->boneData[boneName] = newBoneInfo;
            boneID = skeleton->bone_cnt;
            skeleton->bone_cnt++;
        }
        else
        {
            boneID = skeleton->boneData[boneName].id;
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
} // namespace pkr
