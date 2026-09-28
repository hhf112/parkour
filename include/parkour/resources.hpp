#pragma once

#include "parkour/basic_types.hpp"
#include "parkour/shader.hpp"
#include "parkour/skinned_model.hpp"
#include <parkour/model.hpp>
#include <parkour/util.hpp>

#include <nlohmann/json.hpp>

#include <unordered_map>

class Resources
{
  public:
    std::unordered_map<std::string, Model> models;
    std::unordered_map<std::string, Mesh<SkeletalVert>> meshes;
    std::unordered_map<std::string, SkinnedModel> skinnedModels;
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
