
#pragma once
#include "nlohmann/json.hpp"
#include "parkour/basic_types.hpp"
#include "parkour/renderable.hpp"
#include "parkour/resources.hpp"
#include "parkour/util.hpp"

#include <fstream>
#include <iostream>
#include <string>

#define ER_IVJ(KEY)                                                                                                    \
    {                                                                                                                  \
        std::cerr << "ERROR:: invalid json format for " << (KEY) << '\n';                                              \
        return;                                                                                                        \
    }

#define ER_RNF                                                                                                         \
    {                                                                                                                  \
        std::cerr << "ERROR:prefab: mention all resources in resources.json in the same "                              \
                     "directory as entities.json\n";                                                                   \
        return;                                                                                                        \
    }

class EntityManager
{
  public:
    Resources *mResources;
    std::unordered_map<std::string, Renderable<RiggedModel>> riggedEntities;
    std::unordered_map<std::string, Renderable<StaticModel>> skeletalEntities;
    std::unordered_map<std::string, GLenum> render_formats{{"triangle", GL_TRIANGLES}, {"line", GL_LINES}};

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

        for (auto &[name, data] : file_j.items())
        {
            if (!data["type"].is_string())
                ER_IVJ("type");

            std::string type = data["type"].get<std::string>();

            glm::vec3 position{0.0f};
            glm::vec3 scale{1.0f};
            glm::vec3 rotation{0.0f};
            glm::mat4 tfm;
            std::string model_name = name;

            if (data["position"].is_array())
            {
                std::vector<float> &&floats = data["position"].get<std::vector<float>>();
                if (floats.size() < 3 || floats.size() > 3)
                    ER_IVJ("position")

                position = glm::vec3(floats[0], floats[1], floats[2]);
            }

            if (data["scale"].is_array())
            {
                std::vector<float> &&floats = data["scale"].get<std::vector<float>>();

                if (floats.size() < 3 || floats.size() > 3)
                    ER_IVJ("scale")
                scale = glm::vec3(floats[0], floats[1], floats[2]);
            }

            if (data["rotation"].is_array())
            {
                std::vector<float> &&floats = data["rotation"].get<std::vector<float>>();

                if (floats.size() < 3 || floats.size() > 3)
                    ER_IVJ("rotation")
                rotation = glm::vec3(floats[0], floats[1], floats[2]);
            }
            tfm = util::getEulerTfm(position, scale, rotation);

			Context opts;
            if (data["render_opts"].is_object())
            {
                auto &ropts = data["render_opts"];
                if (ropts["shader"].is_string())
                {
                    std::string shader = ropts["shader"].get<std::string>();
                    if (!mResources->shaders.contains(shader))
                        ER_RNF

                    opts.shader = &mResources->shaders[shader];
                }
                else
                    ER_IVJ("shader")

                if (ropts["format"].is_string())
                {
                    std::string format = ropts["format"].get<std::string>();
                    if (render_formats.count(format))
                        opts.format = render_formats[format];
                    else
                        ER_IVJ("format")
                }

                if (ropts["lineShader"].is_string())
                {
                    std::string shader = ropts["lineShader"].get<std::string>();
                    if (!mResources->shaders.contains(shader))
                        ER_RNF

                    opts.lineShader = &mResources->shaders[shader];
                }

            }
            else
            {
                std::cerr << "entities.json:renderopts required\n";
                return;
            }

            if (data["model"].is_string())
            {

                model_name = data["model"].get<std::string>();
                if (type == "skeletal")
                {
                    if (!mResources->models.count(model_name))
                        ER_RNF
                    skeletalEntities[name] = Renderable<StaticModel>(&mResources->models[model_name], std::move(opts), tfm);
                }
                else
                {
                    if (!mResources->riggedModels.count(model_name))
                        ER_RNF

                    riggedEntities[name] =
                        Renderable<RiggedModel>(&mResources->riggedModels[model_name], std::move(opts), tfm);
                }
            }
        }
    }
};
