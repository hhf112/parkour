#pragma once

#include "parkour/basic_types.hpp"
#include "parkour/render/rigged_model.hpp"
#include "parkour/shader.hpp"
#include <parkour/render/static_model.hpp>
#include <parkour/util.hpp>

#include <nlohmann/json.hpp>

#include <unordered_map>

class Resources
{
  public:
    std::unordered_map<std::string, StaticModel> models;
    std::unordered_map<std::string, Mesh<StaticVertex>> meshes;
    std::unordered_map<std::string, RiggedModel> riggedModels;
    std::unordered_map<std::string, Skeleton> skeletons;
    std::unordered_map<std::string, Shader> shaders;
    std::unordered_map<std::string, Texture> textures;
    std::vector<std::shared_ptr<Material>> materials;

    void loadFromJSON(const std::string &path);

  private:
    std::string curp;

    void loadShaders(nlohmann::json &json_arr);

    void loadModels(nlohmann::json &json_arr);

    void loadMeshes(nlohmann::json &json_obj);

    void loadTextures(nlohmann::json &json_arr, std::vector<Texture> *texturePack = nullptr);

    void writeMetadata(const std::string &directory);
};
