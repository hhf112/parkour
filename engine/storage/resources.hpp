#pragma once

#include "engine/basic_types.hpp"
#include "src/const.hpp"
#include "engine/3d/model.hpp"
#include "engine/shader.hpp"
#include <engine/3d/model.hpp>
#include <engine/util.hpp>

#include <nlohmann/json.hpp>

#include <unordered_map>

namespace pkr
{

struct ResourceStorage
{
  public:
    std::unordered_map<std::string, Mesh<pkr::StaticVertex>> meshes;
    std::unordered_map<RID, StaticModel> statics;
    std::unordered_map<RID, RiggedModel> rigged;
    std::unordered_map<std::string, Shader> shaders;
    std::unordered_map<RID, Rig> rigs;
    std::unordered_map<std::string, pkr::Texture> textures;
    std::vector<std::shared_ptr<pkr::Material>> materials;
};

class ResourceJSONParser
{
  public:
    void loadFromJSON(const std::string &path);

  private:
    IDManager *rids_;
    ResourceStorage *prims_;
    std::string curp_;

    void loadShaders(nlohmann::json &json_arr);
    void loadModels(nlohmann::json &json_arr);
    void loadMeshes(nlohmann::json &json_obj);
    void loadTextures(nlohmann::json &json_arr, std::vector<pkr::Texture> *texturePack = nullptr);
    void writeMetadata(const std::string &directory);
};
} // namespace pkr
