#include "parkour/util.hpp"
#include "parkour/shader.hpp"
#include <iostream>

#define Y_AXIS glm::vec3(0.0f, 1.0f, 0.0f)
#define X_AXIS glm::vec3(1.0f, 0.0f, 0.0f)
#define Z_AXIS glm::vec3(0.0f, 0.0f, 1.0f)

GLenum util::glCheckError_(const char *file, int line)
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

std::string util::TexTypeToStr(TextureType type)
{
    switch (type)
    {
    case DIFFUSE:
        return "diffuseMap";
    case SPECULAR:
        return "sepcularMap";
    case HEIGHT:
        return "heightMap";
    case NORMAL:
        return "normalMap";
    case CUBEMAP:
        return "cubeMap";
    default:
		std::cerr << "invalid tex type\n";
        return "fefault";
    };
}

TextureType util::StrToTexType(const std::string &str)
{
    static std::unordered_map<std::string, TextureType> types{{"diffuseMap", TextureType::DIFFUSE},
                                                              {"specularMap", TextureType::SPECULAR},
                                                              {"heightMap", TextureType::HEIGHT},
                                                              {"normalMap", TextureType::NORMAL},
                                                              {"cubeMap", TextureType::CUBEMAP}};

    if (types.count(str) == 0)
        return TextureType::DEFAULT;

    return types[str];
}

glm::mat4 util::getEulerTfm(glm::vec3 pos, glm::vec3 scale, glm::vec3 rot)
{
    glm::mat4 Tfm = glm::translate(glm::mat4(1.0f), pos);
    Tfm = glm::rotate(Tfm, glm::radians(rot.x), Y_AXIS);
    Tfm = glm::rotate(Tfm, glm::radians(rot.y), X_AXIS);
    Tfm = glm::rotate(Tfm, glm::radians(rot.z), Z_AXIS);
    Tfm = glm::scale(Tfm, scale);

    return Tfm;
}
