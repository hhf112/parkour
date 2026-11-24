#ifndef SHADER_H
#define SHADER_H

#include "src/const.hpp"
#include <glad/glad.h>
#include <glm/glm.hpp>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <variant>

using UniformType = std::variant<glm::vec2, bool, glm::vec3, glm::vec4, glm::mat4, float, int, unsigned int>;

namespace pkr
{
class Shader
{
  public:
    RID rid = 0;
    unsigned int glid = 0;
    Shader() = default;

    mutable std::unordered_map<std::string, GLint> uniformLocations;

    // constructors
    Shader(const char *vertexPath, const char *fragmentPath)
    {
        linkShader(vertexPath, fragmentPath);
    }
    Shader(Shader &shader) = delete;
    Shader(Shader &&shader)
    {
        glid = shader.glid;
        shader.glid = 0;
    }

    // assignment
    Shader &operator=(Shader &shader) = delete;
    Shader &operator=(Shader &&shader)
    {
        glid = shader.glid;
        shader.glid = 0;
        return *this;
    }

    // destructor
    ~Shader()
    {
        glDeleteProgram(glid);
    }

    void use() const
    {
        glUseProgram(glid);
    }

    GLint getUniformLocation(const std::string &name) const
    {
        if (uniformLocations.contains(name))
        {
            return uniformLocations[name];
        }
        else
        {
            GLint loc = glGetUniformLocation(glid, name.c_str());

            // if (loc < 0)
            //     std::cerr << std::format("WARNING: Shader::getUniformLocation called with {} on shader {} that does "
            //                              "NOT exist on the shader\n",
            //                              name, ID);
            return uniformLocations[name] = loc;
        }
    }

    void setUniform(const std::string &field, const UniformType &value)
    {
        std::visit(
            [&field, this](auto &&v) {
                using T = std::decay_t<decltype(v)>;
                if constexpr (std::is_same_v<T, float>)
                    setFloat(field, v);
                else if constexpr (std::is_same_v<T, int>)
                    setInt(field, v);
                else if constexpr (std::is_same_v<T, glm::vec2>)
                    setVec2(field, v);
                else if constexpr (std::is_same_v<T, glm::vec3>)
                    setVec3(field, v);
                else if constexpr (std::is_same_v<T, glm::vec4>)
                    setVec4(field, v);
                else if constexpr (std::is_same_v<T, glm::mat4>)
                    setMat4(field, v);
                else if constexpr (std::is_same_v<T, bool>)
                    setBool(field, v);
                else
                {
                    std::cerr << field << ',' << "unable to set no idea which type.\n";
                }
            },
            value);
    }

    void setBool(const std::string &name, bool value) const
    {
        glUniform1i(getUniformLocation(name), (int)value);
    }

    void setInt(const std::string &name, int value) const
    {
        glUniform1i(getUniformLocation(name), value);
    }

    void setFloat(const std::string &name, float value) const
    {
        glUniform1f(getUniformLocation(name), value);
    }

    void setVec2(const std::string &name, const glm::vec2 &value) const
    {
        glUniform2fv(getUniformLocation(name), 1, &value[0]);
    }
    void setVec2(const std::string &name, float x, float y) const
    {
        glUniform2f(getUniformLocation(name), x, y);
    }

    void setVec3(const std::string &name, const glm::vec3 &value) const
    {
        glUniform3fv(getUniformLocation(name), 1, &value[0]);
    }
    void setVec3(const std::string &name, float x, float y, float z) const
    {
        glUniform3f(getUniformLocation(name), x, y, z);
    }

    void setVec4(const std::string &name, const glm::vec4 &value) const
    {
        glUniform4fv(getUniformLocation(name), 1, &value[0]);
    }
    void setVec4(const std::string &name, float x, float y, float z, float w) const
    {
        glUniform4f(getUniformLocation(name), x, y, z, w);
    }

    void setMat2(const std::string &name, const glm::mat2 &mat) const
    {
        glUniformMatrix2fv(getUniformLocation(name), 1, GL_FALSE, &mat[0][0]);
    }

    void setMat3(const std::string &name, const glm::mat3 &mat) const
    {
        glUniformMatrix3fv(getUniformLocation(name), 1, GL_FALSE, &mat[0][0]);
    }

    void setMat4(const std::string &name, const glm::mat4 &mat) const
    {
        glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, &mat[0][0]);
    }

  private:
    void linkShader(const char *vertexPath, const char *fragmentPath)
    {
        std::string vertexCode;
        std::string fragmentCode;
        std::ifstream vShaderFile;
        std::ifstream fShaderFile;

        vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        try
        {
            vShaderFile.open(vertexPath);
            fShaderFile.open(fragmentPath);
            std::stringstream vShaderStream, fShaderStream;

            vShaderStream << vShaderFile.rdbuf();
            fShaderStream << fShaderFile.rdbuf();

            vShaderFile.close();
            fShaderFile.close();

            vertexCode = vShaderStream.str();
            fragmentCode = fShaderStream.str();
        }
        catch (std::ifstream::failure &e)
        {
            std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << e.what() << std::endl;
        }
        const char *vShaderCode = vertexCode.c_str();
        const char *fShaderCode = fragmentCode.c_str();

        unsigned int vertex, fragment;

        vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vShaderCode, NULL);
        glCompileShader(vertex);
        checkCompileErrors(vertex, "VERTEX");

        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fShaderCode, NULL);
        glCompileShader(fragment);
        checkCompileErrors(fragment, "FRAGMENT");

        glid = glCreateProgram();
        glAttachShader(glid, vertex);
        glAttachShader(glid, fragment);
        glLinkProgram(glid);
        checkCompileErrors(glid, "PROGRAM");

        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }

    void checkCompileErrors(GLuint shader, std::string type)
    {
        GLint success;
        GLchar infoLog[1024];
        if (type != "PROGRAM")
        {
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
            if (!success)
            {
                glGetShaderInfoLog(shader, 1024, NULL, infoLog);
                std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n"
                          << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
            }
        }
        else
        {
            glGetProgramiv(shader, GL_LINK_STATUS, &success);
            if (!success)
            {
                glGetProgramInfoLog(shader, 1024, NULL, infoLog);
                std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n"
                          << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
            }
        }
    }
};
} // namespace pkr
#endif
