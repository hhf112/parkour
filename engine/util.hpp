#pragma once
#include "engine/basic_types.hpp"
#include "engine/shader.hpp"
#include <iostream>

#define Y_AXIS glm::vec3(0.0f, 1.0f, 0.0f)
#define X_AXIS glm::vec3(1.0f, 0.0f, 0.0f)
#define Z_AXIS glm::vec3(0.0f, 0.0f, 1.0f)

#define glCheckError() pkr::util::glCheckError_(__FILE__, __LINE__)

namespace pkr
{

namespace util
{

inline GLenum glCheckError_(const char *file, int line)
{
    GLenum errorCode;
    while ((errorCode = glGetError()) != GL_NO_ERROR)
    {
        std::string error;
        switch (errorCode)
        {
        case GL_INVALID_ENUM:
            error = "INVALID_ENUM";
            break;
        case GL_INVALID_VALUE:
            error = "INVALID_VALUE";
            break;
        case GL_INVALID_OPERATION:
            error = "INVALID_OPERATION";
            break;
        // case GL_STACK_OVERFLOW:                error = "STACK_OVERFLOW"; break;
        // case GL_STACK_UNDERFLOW:               error = "STACK_UNDERFLOW"; break;
        case GL_OUT_OF_MEMORY:
            error = "OUT_OF_MEMORY";
            break;
        case GL_INVALID_FRAMEBUFFER_OPERATION:
            error = "INVALID_FRAMEBUFFER_OPERATION";
            break;
        }
        std::cout << error << " | " << file << " (" << line << ")" << std::endl;
    }
    return errorCode;
}

inline std::string TexTypeToStr(Texture::Type type)
{
    switch (type)
    {
    case pkr::Texture::Type::DIFFUSE:
        return "diffuseMap";
    case pkr::Texture::Type::SPECULAR:
        return "sepcularMap";
    case pkr::Texture::Type::HEIGHT:
        return "heightMap";
    case pkr::Texture::Type::NORMAL:
        return "normalMap";
    case pkr::Texture::Type::CUBEMAP:
        return "cubeMap";
    default:
        std::cerr << "invalid tex type\n";
        return "fefault";
    };
}

inline pkr::Texture::Type StrToTexType(const std::string &str)
{
    static std::unordered_map<std::string, pkr::Texture::Type> types{{"diffuseMap", pkr::Texture::Type::DIFFUSE},
                                                                {"specularMap", pkr::Texture::Type::SPECULAR},
                                                                {"heightMap", pkr::Texture::Type::HEIGHT},
                                                                {"normalMap", pkr::Texture::Type::NORMAL},
                                                                {"cubeMap", pkr::Texture::Type::CUBEMAP}};

    if (types.count(str) == 0)
        return pkr::Texture::Type::DEFAULT;

    return types[str];
}

inline glm::mat4 getEulerTfm(glm::vec3 pos, glm::vec3 scale, glm::vec3 rot)
{
    glm::mat4 Tfm = glm::translate(glm::mat4(1.0f), pos);
    Tfm = glm::rotate(Tfm, glm::radians(rot.x), Y_AXIS);
    Tfm = glm::rotate(Tfm, glm::radians(rot.y), X_AXIS);
    Tfm = glm::rotate(Tfm, glm::radians(rot.z), Z_AXIS);
    Tfm = glm::scale(Tfm, scale);

    return Tfm;
}

inline bool projectOnPlane (const glm::vec3 &v, const glm::vec3 &up, glm::vec3 &out)
{
    glm::vec3 p = v - up * glm::dot (v, up);
    float len2 = glm::dot (p, p);
    if (len2 < 1e-8f)
        return false;
    out = glm::normalize(p * glm::inversesqrt (len2));
    return true;
}

}; // namespace pkr::util
} // namespace pkr
