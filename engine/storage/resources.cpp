#include "engine/storage/resources.hpp"
#include "engine/animation/animation.hpp"
#include "engine/animation/animator.hpp"
#include "engine/basic_types.hpp"
#include "engine/shader.hpp"
#include "engine/3d/model.hpp"
#include "engine/importer/importer.hpp"
#include "engine/json2glm.hpp"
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
        loadModels(json["prims_->statics"]);
        loadMeshes(json["prims_->meshes"]);
        loadTextures(json["prims_->textures"]);
    }
    catch (nlohmann::json::exception &e)
    {
        std::cerr << "ResourceManasger: " << e.what() << '\n';
        std::exit(1);
    }
    writeMetadata(path.substr(0, path.find_last_of("/\\") + 1));
}

void ResourceJSONParser::loadShaders(nlohmann::json &json_arr)
{
    if (!json_arr.is_array())
        return;

    if (json_arr.size() < 3)
        ER_IVJ(curp_)

    for (auto start = json_arr.begin(), end = json_arr.end(); start != end; start = next(start, 3))
    {
        if (!start->is_null())
        {
            if (!start->is_string())
                ER_IVJ(curp_)

            // vertex and fragment shader required
            if (!next(start)->is_string() || !next(start, 2)->is_string())
                continue;

            std::string shader_name = start->get<std::string>();
            std::string vert = next(start)->get<std::string>();
            std::string frag = next(start, 2)->get<std::string>();

            shaders.insert(std::make_pair(shader_name, Shader(vert.data(), frag.data())));
        }
    }
}

void ResourceJSONParser::loadModels(nlohmann::json &json_obj)
{
    AssimpImporter loader(prims_);
    if (!json_obj.is_object())
        return;

    for (auto &[name, data] : json_obj.items())
    {
        if (!data["type"].is_string() || !data["path"].is_string())
            ER_IVJ(curp_)

        std::string type = data["type"].get<std::string>();
        std::string path = data["path"].get<std::string>();

        if (!m_rids->exists(name))
        {
			RID id = m_rids->get(name);
            if (type == "static")
            {
                loader.loadStaticModel(path, id);
            }
            else if (type == "skinned")
            {
                loader.loadRiggedModel(path, id);

                if (data["animations"].is_object())
                {
                    auto &cyclesm = prims_->rigs[id].cycles;
                    for (auto &[cycname, cyc_j] : data["animations"].items())
                    {
                        if (!cyc_j.is_object())
                            continue;

                        if (!cyc_j["nodes"].is_array())
                            continue;

                        AnimNode *prev = new AnimNode();
                        AnimNode *root = prev;
                        for (auto &node_j : cyc_j["nodes"])
                        {
                            if (!node_j["path"].is_string())
                                continue;
                            auto &loop_j = node_j["loop"];
                            auto &interrupt_j = node_j["interrupt"];

                            if (!animations.contains(path))
                                animations[path] = Animation(path, &rigs[modname]);
                            bool loop = loop_j.is_boolean() ? loop_j.get<boolean>() : true;
                            bool interrupt = interrupt_j.is_boolean() ? interrupt_j.get<boolean>() : true;

                            prev->next = new AnimNode(&animations[path], nullptr);
                            prev = prev->next;
                        }

                        bool loop = cyc_j["loop"].is_boolean() ? cyc_j["loop"].get<bool>() : true;
                        bool interrupt = cyc_j["interrupt"].is_boolean() ? cyc_j["interrupt"].get<bool>() : true;

                        cyclesm[cycname] = AnimCycle(root->next, loop, interrupt);
                    }
                }
            }
        }
    }
}

void ResourceJSONParser::loadMeshes(nlohmann::json &json_obj)
{
    if (!json_obj.is_object())
        return;

    if (json_obj.is_object())
    {
        for (auto &[meshname, data] : json_obj.items())
        {

            std::vector<pkr::StaticVertex> vertices;
            if (data["vertices"].is_object())
            {

                auto &v_j = data["vertices"];
                std::vector<glm::vec3> &&positions = json2glm::vecvec3(v_j["positions"]);
                std::vector<glm::vec3> &&normals = json2glm::vecvec3(v_j["normals"]);
                std::vector<glm::vec3> &&tangents = json2glm::vecvec3(v_j["tangents"]);
                std::vector<glm::vec3> &&bitangents = json2glm::vecvec3(v_j["bitangents"]);
                std::vector<glm::vec2> &&texcoords = json2glm::vecvec2(v_j["texcoords"]);
                std::vector<glm::vec4> &&colors = json2glm::vecvec4(v_j["colors"]);

                pkr::StaticVertex vertex;
                for (int vertexIndex = 0; vertexIndex < positions.size(); vertexIndex++)
                {
                    if (vertexIndex < positions.size())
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
            if (data["indices"].is_array())
                indices = data["indices"].get<std::vector<unsigned int>>();

            AssimpImporter loader(prims_);
            std::shared_ptr<pkr::Material> material = nullptr;
            if (data["prims_->materials"].is_object())
            {
                material = std::make_shared<pkr::Material>();
                auto &materials_j = data["prims_->materials"];
                for (auto &[type, path] : materials_j.items())
                {
                    if (!path.is_string())
                        continue;
                    std::string path_str = path.get<std::string>();
                    pkr::Texture *ptr;
                    if (!prims_->textures.contains(path_str))
                    {

                        prims_->textures[path].type = pkr::util::StrToTexType(type);
                        if (prims_->textures[path].type == pkr::Texture::Type::CUBEMAP)
                        {
                            prims_->textures[path].id = loader.loadCubeMapFromFile(path_str);
                        }
                        else
                            prims_->textures[path].id = loader.textureFromFile(path_str);
                        prims_->textures[path].path = path_str;
                    }

                    switch (prims_->textures[path].type)
                    {
                    case pkr::Texture::Type::DIFFUSE:
                        material->diffuseMap = &prims_->textures[path];
                        break;
                    case pkr::Texture::Type::SPECULAR:
                        material->specularMap = &prims_->textures[path];
                        break;
                    case pkr::Texture::Type::CUBEMAP:
                        material->cubeMap = &prims_->textures[path];
                        break;
                    case pkr::Texture::Type::NORMAL:
                        material->normalMap = &prims_->textures[path];
                        break;
                    default:
                        break;
                    }
                }
            }

            if (material)
                prims_->materials.push_back(std::move(material));
            prims_->meshes[meshname] = Mesh<pkr::StaticVertex>(std::move(vertices), std::move(indices), GL_STATIC_DRAW,
                                                       prims_->materials[prims_->materials.size() - 1]);
            prims_->statics[meshname + "Model"] = StaticModel({prims_->meshes[meshname]});
            prims_->statics[meshname + "Model"].calcBounds();
        }
    }
}

void ResourceJSONParser::loadTextures(nlohmann::json &j, std::vector<pkr::Texture> *texturePack) {}

void ResourceJSONParser::writeMetadata(const std::string &directory)

{
    std::string path = directory + "/metadeta.json";
    std::fstream metadetaJSON{path, std::ios::out};

    std::string contents = "{";

    for (const auto &[name, model] : prims_->statics)
    {
        const auto &bounds = model.getBounds();
        auto min = bounds.Min;
        auto max = bounds.Max;
        auto center = bounds.Center;

        contents += std::format(R"(
	"{}": {{
		"min": [{}, {}, {}],
		"max": [{}, {}, {}],
		"center": [{}, {}, {}],
		"height": {},
		"width": {},
		"depth": {}
	}},)",
                                name, min.x, min.y, min.z, max.x, max.y, max.z, center.x, center.y, center.z,
                                bounds.getHeight(), bounds.getWidth(), bounds.getDepth());
    }
    std::size_t last_comma_pos = contents.find_last_of(',');
    if (last_comma_pos != std::string::npos)
    {
        contents.erase(last_comma_pos, 1);
    }
    contents += "\r\n}";
    metadetaJSON.write(contents.data(), contents.size());
}
} // namespace pkr
