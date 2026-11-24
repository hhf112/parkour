#pragma once

#include "engine/3d/model.hpp"
#include "engine/basic_types.hpp"
#include "engine/shader.hpp"
#include "src/const.hpp"
#include <engine/3d/model.hpp>
#include <engine/util.hpp>

#include <nlohmann/json.hpp>

#include <unordered_map>

namespace pkr
{

struct ResourceStorage
{
  private:
    std::unordered_map<RID, StaticModel> static_models;
    std::unordered_map<RID, RiggedModel> rigged_models;
    std::unordered_map<RID, Rig> rigs;

  public:
    std::unordered_map<RID, Shader> shaders;
    std::unordered_map<RID, Animation> animations;
    std::unordered_map<std::string, pkr::Texture> textures;

    Rig &get_rig(RID id)
    {
        if (!rigs.contains(id))
            rigs.insert(std::make_pair(id, Rig(id)));

        return rigs[id];
    }
    StaticModel &get_static_model(RID id)
    {
        if (!static_model_exists(id))
            static_models.insert(std::make_pair(id, StaticModel(id)));

        return static_models[id];
    }

    bool static_model_exists(RID id)
    {
        return static_models.contains(id);
    }

    RiggedModel &get_rigged_model(RID id)
    {
        if (!rigged_model_exists(id))
            rigged_models.insert(std::make_pair(id, RiggedModel(id)));

        return rigged_models[id];
    }

    bool rigged_model_exists(RID id)
    {
        return rigged_models.contains(id);
    }
};

class ResourceJSONParser
{
  public:
    ResourceJSONParser(ResourceStorage *storage, RIDManager *ids) : rids_{ids}, storage_{storage} {}
    void loadFromJSON(const std::string &path);

  private:
    RIDManager *rids_;
    ResourceStorage *storage_;
    std::string curp_;

    void loadShaders(nlohmann::json &json_arr);
    void loadModels(nlohmann::json &json_arr);
    void loadMeshes(nlohmann::json &json_obj);
    void loadTextures(nlohmann::json &json_arr, std::vector<pkr::Texture> *texturePack = nullptr);
};
} // namespace pkr
