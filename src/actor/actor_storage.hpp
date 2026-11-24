
#pragma once
#include "engine/basic_types.hpp"
#include "engine/json2glm.hpp"
#include "engine/storage/resources.hpp"
#include "nlohmann/json.hpp"
#include "src/actor/actor.hpp"

#include <fstream>
#include <iostream>
#include <string>

#define return__json_format(KEY)                                                                                       \
    {                                                                                                                  \
        std::cerr << "ERROR:: invalid json format for " << (KEY) << '\n';                                              \
        return;                                                                                                        \
    }

#define return__asset_not_loaded                                                                                       \
    {                                                                                                                  \
        std::cerr << "ERROR:prefab: mention all resources in resources.json in the same "                              \
                     "directory as entities.json\n";                                                                   \
        return;                                                                                                        \
    }

namespace pkr
{
class EntityRecord
{
  public:
    ResourceStorage *storage_;
    std::unordered_map<std::string, Actor<RiggedModel>> rigged_actors;
    std::unordered_map<std::string, Actor<StaticModel>> static_actors;
    std::unordered_map<std::string, GLenum> render_formats{{"triangle", GL_TRIANGLES}, {"line", GL_LINES}};
};

struct PrefabJSONParser
{
    ResourceStorage *storage_;
    EntityRecord *actors;
    RIDManager *rids_;

    // constructor
    PrefabJSONParser(ResourceStorage *ptr, EntityRecord *actors_, RIDManager *rids)
        : storage_{ptr}, actors{actors_}, rids_{rids}
    {
    }

    void loadEntitiesFromJSON(const std::string &path)
    {
        nlohmann::json file_j;
        {
            std::fstream file{path, std::ios::in};
            if (!file)
            {
                std::cerr << "ERROR: SCENE_LOADER: invalid path\n;";
            }
            file >> file_j;
        }

        if (!file_j.is_object())
        {
            std::cerr << "ERROR: entity parser requires an object.\n";
            return;
        }

        for (auto &[a_name, a_j] : file_j.items())
        {
            if (a_j["type"].is_string())
            {

                std::string type = a_j["type"].get<std::string>();

                glm::vec3 position(0.f);
                if (a_j["position"].is_array())
                    position = json2glm::vec3(a_j["position"]);
                glm::vec3 rotation(0.f);
                if (a_j["rotation"].is_array())
                    rotation = json2glm::vec3(a_j["rotation"]);
                glm::vec3 scale(1.f);
                if (a_j["scale"].is_array())
                    scale = json2glm::vec3(a_j["scale"]);

                pkr::RenderContext opts;
                if (a_j["render_opts"].is_object())
                {
                    auto &ropts = a_j["render_opts"];
                    if (ropts["shader"].is_string())
                    {
                        std::string sdr_name = ropts["shader"].get<std::string>();
                        if (!rids_->exists("Sdr__" + sdr_name))
                            return__asset_not_loaded

                                opts.shader = &storage_->shaders[rids_->get(sdr_name)];
                    }

                    if (ropts["hb_shader"].is_string())
                    {
                        std::string sdr_name = ropts["hb_shader"].get<std::string>();
                        if (!rids_->exists("Sdr__" + sdr_name))
                            return__asset_not_loaded

                                opts.hb_shader = &storage_->shaders[rids_->get(sdr_name)];
                    }

                    if (ropts["format"].is_string())
                    {
                        std::string format = ropts["format"].get<std::string>();
                        if (actors->render_formats.count(format))
                            opts.format = actors->render_formats[format];
                        else
                            return__json_format("format")
                    }
                }
                else
                {
                    std::cerr << "WARNING: render_opts not provided for " << a_name << '\n';
                    return;
                }

                if (a_j["model"].is_string())
                {

                    std::string md_name = a_j["model"].get<std::string>();
                    if (type == "static")
                    {

                        RID id = rids_->get("StMdl__" + md_name);
                        if (!storage_->static_model_exists(id))
                            return__asset_not_loaded

                                actors->static_actors[a_name] = Actor<StaticModel>(
                                &storage_->get_static_model(id), std::move(opts), position, rotation, scale);
                    }
                    else if (type == "skinned")
                    {

                        RID id = rids_->get("RgMdl__" + md_name);
                        if (!storage_->rigged_model_exists(id))
                            return__asset_not_loaded

						actors->rigged_actors[a_name] = Actor<RiggedModel>(
						&storage_->get_rigged_model(id), std::move(opts), position, rotation, scale);
                    }
                    else
                        continue;
                }
            }
        }
    }
};
} // namespace pkr
