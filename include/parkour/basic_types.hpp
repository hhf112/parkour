#pragma once
#include "parkour/shader.hpp"

#include <assimp/scene.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stbi/stb_image.h>

#include <map>


struct RenderOpts
{
    Shader *shader = nullptr;
    Shader *lineShader = nullptr;
    GLenum format = GL_TRIANGLES;
    bool showBoundaries = false;
    std::unordered_map<std::string, UniformType> uniforms;
};

struct SkeletalVert
{
    glm::vec4 Color{glm::vec4(1.0f)};
    glm::vec3 Position;
    glm::vec3 Normal{glm::vec3(0.0f)};
    glm::vec3 Tangent;
    glm::vec3 Bitangent;
    glm::vec2 TexCoords{glm::vec2{0.0f}};
};

#define MAX_BONE_INFLUENCE 4
#define MAX_BONE_WEIGHTS 4

struct SkinnedVert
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

enum TextureType
{
    DIFFUSE,
    SPECULAR,
    HEIGHT,
    NORMAL,
    CUBEMAP,
    DEFAULT
};

struct Texture
{
    unsigned int id;
    TextureType type;
    std::string path;
};

struct Material
{
    Texture* diffuseMap;
    Texture* specularMap;
    Texture* normalMap;
    Texture* cubeMap;
    float diffuse = 0.5f;
    float spec = 1.5f;
};

struct BoneInfo
{
    /*id is index in finalBoneMatrices*/
    int id;

    /*offset matrix transforms vertex from model space to bone space*/
    glm::mat4 offset;
};

struct Skeleton
{
	std::string name;
    std::map<std::string, BoneInfo> boneInfoMap;
    int boneCounter = 0;
};
