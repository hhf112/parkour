#pragma once

#include <assimp/material.h>
#include <assimp/scene.h>

#include "parkour/basic_types.hpp"
#include "parkour/resources.hpp"
#include "parkour/render/rigged_model.hpp"

#include <string>
#include <vector>


class ModelLoader
{
  public:
    ModelLoader() = delete;
    ModelLoader(Resources *ptr)
    {
        m_resources = ptr;
    }

    StaticModel &loadStaticModel(std::string const &path, const std::string &name);
    RiggedModel &loadSkinnedModel(std::string const &path, const std::string &name);

    unsigned int textureFromFile(const std::string &path, bool gamma = false);
    unsigned int textureFromFileSkinned(const char *path, bool gamma = false);
    unsigned int loadCubeMapFromFile(const std::string &path);
    std::vector<unsigned char> getFacePixels(int faceX, int faceY, int faceWidth, int faceHeight,
                                             const unsigned char *data, int width, int height, uint8_t channels);

  private:
    Resources *m_resources;
    std::string curDir;

    // skeletal
    void processStaticNode(aiNode *node, const aiScene *scene, const glm::mat4 &transform,
                             StaticModel &model);
    Mesh<StaticVertex> processStaticMesh(aiMesh *mesh, const aiScene *scene, const glm::mat4 &transform,
                                                        StaticModel &model);

    //  rigged
    void processSkinnedNode(aiNode *node, const aiScene *scene, std::vector<Mesh<RiggedVertex>> &meshes,
                            Skeleton *skeleton);
    Mesh<RiggedVertex> processSkinnedMesh(aiMesh *mesh, const aiScene *scene, Skeleton *skeleton);
    void SetVertexBoneDataToDefault(RiggedVertex &vertex);
    void SetVertexBoneData(RiggedVertex &vertex, int boneID, float weight);
    void ExtractBoneWeightForVertices(std::vector<RiggedVertex> &vertices, Skeleton *skeleton, aiMesh *mesh,
                                      const aiScene *scene);

    // textures
    std::shared_ptr<Material> loadMaterials(aiMesh *mesh, const aiScene *scene, glm::vec4 &baseColor,
                                                         const std::string &modelname);
    Texture *loadMaterialTextures(const aiScene *scene, aiMaterial *mat, aiTextureType type,
                                               Texture::Type typeName);
    unsigned int textureFromEmbedding(const aiScene *scene, unsigned int index);
};
