#pragma once
#include "src/const.hpp"
#include "engine/shader.hpp"

#include <assimp/scene.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#define MAX_BONE_INFLUENCE 4
#define MAX_BONE_WEIGHTS 4

namespace pkr
{

class StaticModel;
class RiggedModel;

struct IDManager
{
    IDManager() = delete;
    static std::unordered_map<std::string, RID> ids;
    static bool exists(const std::string &str)
    {
        return ids.contains(str);
    }
    static RID get_id(const std::string &str)
    {
        static RID curid = 0;
        return ids[str] = curid++;
    }
};

struct Context
{
    Shader *shader = nullptr;
    Shader *lineShader = nullptr;
    GLenum format = GL_TRIANGLES;
    bool showBoundaries = false;
    std::unordered_map<std::string, UniformType> uniforms;
};

struct StaticVertex
{
    glm::vec3 Position;
    glm::vec3 Normal{glm::vec3(0.0f)};
    glm::vec2 TexCoords{glm::vec2{0.0f}};
    glm::vec3 Tangent;
    glm::vec3 Bitangent;
    glm::vec4 Color{glm::vec4(1.0f)};
};

struct RiggedVertex
{
    glm::vec3 Position;
    glm::vec3 Normal{glm::vec3(0.0f)};
    glm::vec2 TexCoords{glm::vec2{0.0f}};
    glm::vec3 Tangent;
    glm::vec3 Bitangent;
    glm::vec4 Color{glm::vec4(1.0f)};
    int m_BoneIDs[MAX_BONE_INFLUENCE];
    float m_Weights[MAX_BONE_INFLUENCE];
};

struct Texture
{
    enum Type
    {
        DIFFUSE,
        SPECULAR,
        HEIGHT,
        NORMAL,
        CUBEMAP,
        DEFAULT
    };
    unsigned int id;
    Type type;
    std::string path;
};

struct Material
{
    pkr::Texture *diffuseMap;
    pkr::Texture *specularMap;
    pkr::Texture *normalMap;
    pkr::Texture *cubeMap;
    float diffuse = 0.5f;
    float specular = 0.5f;
    float ambient = 0.2f;
};

struct BoneInfo
{
    int id;
    glm::mat4 offset;
};

} // namespace pkr
