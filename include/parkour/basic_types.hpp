#pragma once
#include "parkour/shader.hpp"

#include <assimp/scene.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stbi/stb_image.h>

#define MAX_BONE_INFLUENCE 4
#define MAX_BONE_WEIGHTS 4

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
    Texture *diffuseMap;
    Texture *specularMap;
    Texture *normalMap;
    Texture *cubeMap;
    float diffuse = 0.5f;
    float specular = 0.5f;
    float ambient = 0.2f;
};

class Skeleton;
struct BoneInfo
{
    int id;
    glm::mat4 offset;
};
