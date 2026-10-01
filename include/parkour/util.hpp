#pragma once
#include "parkour/basic_types.hpp"
#include "parkour/shader.hpp"
#include <iostream>


#define Y_AXIS glm::vec3(0.0f, 1.0f, 0.0f)
#define X_AXIS glm::vec3(1.0f, 0.0f, 0.0f)
#define Z_AXIS glm::vec3(0.0f, 0.0f, 1.0f)

#define glCheckError() util::glCheckError_(__FILE__, __LINE__)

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
    case Texture::Type::DIFFUSE:
        return "diffuseMap";
    case Texture::Type::SPECULAR:
        return "sepcularMap";
    case Texture::Type::HEIGHT:
        return "heightMap";
    case Texture::Type::NORMAL:
        return "normalMap";
    case Texture::Type::CUBEMAP:
        return "cubeMap";
    default:
        std::cerr << "invalid tex type\n";
        return "fefault";
    };
}

inline Texture::Type StrToTexType(const std::string &str)
{
    static std::unordered_map<std::string, Texture::Type> types{
        {"diffuseMap", Texture::Type::DIFFUSE},
        {"specularMap", Texture::Type::SPECULAR},
        {"heightMap", Texture::Type::HEIGHT},
        {"normalMap", Texture::Type::NORMAL},
        {"cubeMap", Texture::Type::CUBEMAP}};

    if (types.count(str) == 0)
        return Texture::Type::DEFAULT;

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

} // namespace util
