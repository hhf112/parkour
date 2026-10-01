#include "parkour/resources.hpp"
#include "parkour/animation.hpp"
#include "parkour/basic_types.hpp"
#include "parkour/json2glm.hpp"
#include "parkour/render/static_model.hpp"
#include "parkour/model_loader.hpp"
#include "parkour/shader.hpp"
#include "parkour/util.hpp"

#include <rpc.h>

#define ER_IVJ(PATH)                                                                                                   \
    {                                                                                                                  \
        std::cerr << "ER:" << (PATH) << ":invalid json format:" << '\n';                                               \
        return;                                                                                                        \
    }

void Resources::loadFromJSON(const std::string &path)
{
    curp = path;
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
    writeMetadata(path.substr(0, path.find_last_of("/\\") + 1));
}

void Resources::loadShaders(nlohmann::json &json_arr)
{
    if (!json_arr.is_array())
        return;

    if (json_arr.size() < 3)
        ER_IVJ(curp)

    for (auto start = json_arr.begin(), end = json_arr.end(); start != end; start = next(start, 3))
    {
        if (!start->is_null())
        {
            if (!start->is_string())
                ER_IVJ(curp)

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

void Resources::loadModels(nlohmann::json &json_obj)
{
    ModelLoader loader(this);
    if (!json_obj.is_object())
        return;

    for (auto &[name, data] : json_obj.items())
    {
        if (!data["type"].is_string() || !data["path"].is_string())
            ER_IVJ(curp)

        std::string type = data["type"].get<std::string>();
        std::string path = data["path"].get<std::string>();

        if (!models.count(name))
        {
            if (type == "skeletal")
            {
                loader.loadStaticModel(path, name);
            }
            else
            {
                loader.loadSkinnedModel(path, name);

                if (data["animations"].is_object())
                {
                    for (auto &[anim_name, path] : data["animations"].items())
                    {
                        if (!path.is_string())
                            continue;

                        riggedModels[name].animations[anim_name] =
                            Animation(path.get<std::string>(), &skeletons[name]);
                    }
                }
            }
        }
    }
}

void Resources::loadMeshes(nlohmann::json &json_obj)
{
    if (!json_obj.is_object())
        return;

    if (json_obj.is_object())
    {
        for (auto &[meshname, data] : json_obj.items())
        {

            std::vector<StaticVertex> vertices;
            if (data["vertices"].is_object())
            {

                auto &v_j = data["vertices"];
                std::vector<glm::vec3> &&positions = json2glm::vecvec3(v_j["positions"]);
                std::vector<glm::vec3> &&normals = json2glm::vecvec3(v_j["normals"]);
                std::vector<glm::vec3> &&tangents = json2glm::vecvec3(v_j["tangents"]);
                std::vector<glm::vec3> &&bitangents = json2glm::vecvec3(v_j["bitangents"]);
                std::vector<glm::vec2> &&texcoords = json2glm::vecvec2(v_j["texcoords"]);
                std::vector<glm::vec4> &&colors = json2glm::vecvec4(v_j["colors"]);

                StaticVertex vertex;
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

            ModelLoader loader(this);
            std::shared_ptr<Material> material = nullptr;
            if (data["materials"].is_object())
            {
                material = std::make_shared<Material>();
                auto &materials_j = data["materials"];
                for (auto &[type, path] : materials_j.items())
                {
                    if (!path.is_string())
                        continue;
                    std::string path_str = path.get<std::string>();
                    Texture *ptr;
                    if (!textures.contains(path_str))
                    {

                        textures[path].type = util::StrToTexType(type);
                        if (textures[path].type == Texture::Type::CUBEMAP)
                        {
                            textures[path].id = loader.loadCubeMapFromFile(path_str);
                        }
                        else
                            textures[path].id = loader.textureFromFile(path_str);
                        textures[path].path = path_str;
                    }

                    switch (textures[path].type)
                    {
                    case Texture::Type::DIFFUSE:
                        material->diffuseMap = &textures[path];
                        break;
                    case Texture::Type::SPECULAR:
                        material->specularMap = &textures[path];
                        break;
                    case Texture::Type::CUBEMAP:
                        material->cubeMap = &textures[path];
                        break;
                    case Texture::Type::NORMAL:
                        material->normalMap = &textures[path];
                        break;
                    default:
                        break;
                    }
                }
            }

            if (material)
                materials.push_back(std::move(material));
            meshes[meshname] =
                Mesh<StaticVertex>(std::move(vertices), std::move(indices), materials[materials.size() - 1]);
            models[meshname + "Model"] = StaticModel({meshes[meshname]});
            models[meshname + "Model"].calcBounds();
        }
    }
}

void Resources::loadTextures(nlohmann::json &j, std::vector<Texture> *texturePack) {}

void Resources::writeMetadata(const std::string &directory)

{
    std::string path = directory + "/metadeta.json";
    std::fstream metadetaJSON{path, std::ios::out};

    std::string contents = "{";

    for (const auto &[name, model] : models)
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
