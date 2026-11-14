#pragma once

#include <assimp/material.h>
#include <assimp/scene.h>

#include "engine/basic_types.hpp"
#include "engine/3d/model.hpp"
#include "engine/storage/resources.hpp"

#include <string>
#include <vector>

namespace pkr
{
class AssimpImporter
{
  public:
    AssimpImporter() = delete;
    AssimpImporter(ResourceStorage *ptr)
    {
        prims_ = ptr;
    }

    StaticModel &loadStaticModel(std::string const &path, RID ID);
    RiggedModel &loadRiggedModel(std::string const &path, RID ID);

    unsigned int textureFromFile(const std::string &path, bool gamma = false);
    unsigned int textureFromFileRigged(const char *path, bool gamma = false);
    unsigned int loadCubeMapFromFile(const std::string &path);
    std::vector<unsigned char> getFacePixels(int faceX, int faceY, int faceWidth, int faceHeight,
                                             const unsigned char *data, int width, int height, uint8_t channels);

  private:
    ResourceStorage *prims_;
    std::string curDir;

    // static
    void processStaticNode(aiNode *node, const aiScene *scene, const glm::mat4 &transform, StaticModel &model);
    Mesh<pkr::StaticVertex> processStaticMesh(aiMesh *mesh, const aiScene *scene, const glm::mat4 &transform,
                                              StaticModel &model);

    //  rigged
    void processRiggedNode(aiNode *node, const aiScene *scene, std::vector<Mesh<pkr::RiggedVertex>> &meshes,
                           Rig *skeleton);
    Mesh<pkr::RiggedVertex> processRiggedMesh(aiMesh *mesh, const aiScene *scene, Rig *skeleton);
    void SetVertexBoneDataToDefault(pkr::RiggedVertex &vertex);
    void SetVertexBoneData(pkr::RiggedVertex &vertex, int boneID, float weight);
    void ExtractBoneWeightForVertices(std::vector<pkr::RiggedVertex> &vertices, Rig *skeleton, aiMesh *mesh,
                                      const aiScene *scene);

    // textures
    std::shared_ptr<pkr::Material> loadMaterials(aiMesh *mesh, const aiScene *scene, glm::vec4 &baseColor, RID id);
    pkr::Texture *loadMaterialTextures(const aiScene *scene, aiMaterial *mat, aiTextureType type,
                                       pkr::Texture::Type typeName);
    unsigned int textureFromEmbedding(const aiScene *scene, unsigned int index);
};
} // namespace pkr
