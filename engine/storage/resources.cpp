#include "engine/storage/resources.hpp"
#include "engine/3d/model.hpp"
#include "engine/animation/animation.hpp"
#include "engine/animation/animator.hpp"
#include "engine/basic_types.hpp"
#include "engine/importer/importer.hpp"
#include "engine/json2glm.hpp"
#include "engine/shader.hpp"
#include "engine/util.hpp"

#include <cstdlib>
#include <rpc.h>

#define ER_IVJ(PATH)                                                                                                   \
    {                                                                                                                  \
        std::cerr << "ER:" << (PATH) << ":invalid json format:" << '\n';                                               \
        return;                                                                                                        \
    }

namespace pkr
{
void ResourceJSONParser::loadFromJSON(const std::string &path)
{
    curp_ = path;
    try
    {
        nlohmann::json json;
        {
            std::fstream jsonFile{path, std::ios::in};
            if (!jsonFile)
            {
                std::cerr << "ERROR: invalid file path provided\n";
                return;
            }
            jsonFile >> json;
        }

        loadShaders(json["shaders"]);
        loadModels(json["models"]);
        loadMeshes(json["meshes"]);
        loadTextures(json["textures"]);
    }
    catch (nlohmann::json::exception &e)
    {
        std::cerr << "ResourceManasger: " << e.what() << '\n';
        std::exit(1);
    }
}

void ResourceJSONParser::loadShaders(nlohmann::json &json_arr)
{
    if (!json_arr.is_array())
        return;

    for (auto &s_j : json_arr)
    {
        if (s_j["id"].is_string() && s_j["vert"].is_string() && s_j["frag"].is_string())
        {
            std::string vertex = s_j["vert"].get<std::string>(), fragment = s_j["frag"].get<std::string>(),
                        sd_name = s_j["id"].get<std::string>();

            // std::cerr << std::filesystem::absolute(vertex) << ',' << std::filesystem::absolute(fragment) << '\n';
            RID id = rids_->get("Sdr__" + sd_name);
            storage_->shaders[id] = Shader(vertex.data(), fragment.data());
            storage_->shaders[id].rid = id;
        }
    }
}

void ResourceJSONParser::loadModels(nlohmann::json &json_arr)
{
    if (json_arr.is_array())
    {
        Importer loader(storage_);
        for (auto &mdl_j : json_arr)
        {
            if (mdl_j["id"].is_string() && mdl_j["path"].is_string())
            {
                std::string mdl_name = mdl_j["id"].get<std::string>();
                std::string type = mdl_j["type"].is_string() ? mdl_j["type"].get<std::string>() : "static";
                std::string path = mdl_j["path"].get<std::string>();
                if (!rids_->exists(path))
                {
                    RID id = rids_->get(path);
                    if (type == "static")
                    {
                        if (rids_->exists("StMdl" + mdl_name))
                            std::cerr << "warning: duplicate model name found for " << mdl_name
                                      << ". model data has been overwritten.\n";
                        rids_->duplicate("StMdl__" + mdl_name, path);
                        loader.loadStaticModel(path, id);
                    }
                    else if (type == "skinned")
                    {
                        if (rids_->exists("RgMdl__" + mdl_name))
                            std::cerr << "warning: duplicate model name found for " << mdl_name
                                      << ". model data has been overwritten.\n";
                        rids_->duplicate("RgMdl__" + mdl_name, path);

                        RID rig_rid = rids_->get("RgMdl__" + mdl_name + ".rig");
                        loader.loadRiggedModel(path, id, rig_rid);

                        if (mdl_j["animations"].is_object())
                        {
                            Rig *rig = &storage_->get_rig(rig_rid);
                            auto &c = rig->cycles;
                            for (auto &[c_name, c_j] : mdl_j["animations"].items())
                            {
                                if (c_j.is_object() && c_j["nodes"].is_array())
                                {
                                    AnimCycle *c = rig->newCycle(c_name);
                                    AnimNode *n = new AnimNode();
                                    c->root = n;
                                    for (auto &n_j : c_j["nodes"])
                                    {
                                        if (n_j["path"].is_string())
                                        {
                                            std::string anim_path = n_j["path"].get<std::string>();
                                            if (!rids_->exists(anim_path))
                                            {
                                                RID anim_rid = rids_->get(anim_path);
                                                storage_->animations[anim_rid] = Animation(path, rig, anim_rid);
                                            }
                                            n->anim = &storage_->animations[rids_->get(anim_path)];
                                            if (n_j["loop"].is_boolean())
                                                n->loop = n_j["loop"].get<boolean>();
                                            if (n_j["interrupt"].is_boolean())
                                                n->interrupt = n_j["interrupt"].get<boolean>();

                                            n->next = new AnimNode();
                                            n = n->next;
                                        }
                                    }

                                    if (c_j["loop"].is_boolean())
                                        c->loop = c_j["loop"].get<boolean>();
                                    if (c_j["interrupt"].is_boolean())
                                        c->interrupt = c_j["interrupt"].get<boolean>();
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void ResourceJSONParser::loadMeshes(nlohmann::json &json_arr)
{

    if (json_arr.is_array())
    {
        for (auto &ms_j : json_arr)
        {
            std::string ms_name = ms_j["id"].get<std::string>();
            RID id = rids_->get("StMdl__" + ms_name);

            std::vector<pkr::StaticVertex> vertices;
            if (ms_j["vertices"].is_object())
            {
                auto &v_j = ms_j["vertices"];
                std::vector<glm::vec3> &&positions = json2glm::vecvec3(v_j["positions"]),
                                       &&normals = json2glm::vecvec3(v_j["normals"]),
                                       &&tangents = json2glm::vecvec3(v_j["tangents"]),
                                       &&bitangents = json2glm::vecvec3(v_j["bitangents"]);
                std::vector<glm::vec2> &&texcoords = json2glm::vecvec2(v_j["texcoords"]);
                std::vector<glm::vec4> &&colors = json2glm::vecvec4(v_j["colors"]);

                pkr::StaticVertex vertex;
                for (int vertexIndex = 0; vertexIndex < positions.size(); vertexIndex++)
                {
                    vertex.Position = positions[vertexIndex];
                    if (vertexIndex < normals.size())
                        vertex.Normal = normals[vertexIndex];
                    if (vertexIndex < tangents.size())
                        vertex.Tangent = tangents[vertexIndex];
                    if (vertexIndex < bitangents.size())
                        vertex.Bitangent = bitangents[vertexIndex];
                    if (vertexIndex < texcoords.size())
                        vertex.TexCoords = texcoords[vertexIndex];
                    if (vertexIndex < colors.size())
                        vertex.Color = colors[vertexIndex];

                    vertices.emplace_back(std::move(vertex));
                }
            }

            std::vector<unsigned int> indices;
            if (ms_j["indices"].is_array())
                indices = std::move(ms_j["indices"].get<std::vector<unsigned int>>());
            else
            {
                indices.resize(vertices.size());
                for (int i = 0; i < vertices.size(); i++)
                    indices[i] = i;
            }

            pkr::Importer loader(storage_);
            Material *mt = nullptr;
            if (ms_j["materials"].is_object())
            {
                mt = new Material();
                auto &mt_j = ms_j["materials"];
                for (auto &[mt_type, mt_path_j] : mt_j.items())
                {
                    if (!mt_path_j.is_string())
                        continue;
                    std::string mt_path = mt_path_j.get<std::string>();
                    pkr::Texture *ptr;
                    if (!storage_->textures.contains(mt_path))
                    {

                        storage_->textures[mt_path].type = pkr::util::StrToTexType(mt_type);
                        if (storage_->textures[mt_path].type == pkr::Texture::Type::CUBEMAP)
                        {
                            storage_->textures[mt_path].id = loader.loadCubeMapFromFile(mt_path);
                        }
                        else
                            storage_->textures[mt_path].id = loader.textureFromFile(mt_path);
                        storage_->textures[mt_path].path = mt_path;
                    }

                    switch (storage_->textures[mt_path].type)
                    {
                    case pkr::Texture::Type::DIFFUSE:
                        mt->diffuseMap = &storage_->textures[mt_path];
                        break;
                    case pkr::Texture::Type::SPECULAR:
                        mt->specularMap = &storage_->textures[mt_path];
                        break;
                    case pkr::Texture::Type::CUBEMAP:
                        mt->cubeMap = &storage_->textures[mt_path];
                        break;
                    case pkr::Texture::Type::NORMAL:
                        mt->normalMap = &storage_->textures[mt_path];
                        break;
                    default:
                        break;
                    }
                }
            }

            storage_->get_static_model(id).meshes.push_back(
                Mesh(std::move(vertices), std::move(indices), GL_STATIC_DRAW, mt));
        }
    }
}

/* will do when needed */
void ResourceJSONParser::loadTextures(nlohmann::json &j, std::vector<pkr::Texture> *texturePack) {}

} // namespace pkr
