#pragma once

#include "engine/basic_types.hpp"
#include <engine/shader.hpp>
#include <engine/util.hpp>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>

#define MAX_BONE_INFLUENCE 4

namespace pkr
{
template <typename VertType> class Mesh
{
    static_assert(std::is_same_v<VertType, pkr::StaticVertex> || std::is_same_v<VertType, RiggedVertex>,
                  "Mesh only accepts StaticVertex or RiggedVertex types");

  public:
    // mesh Data
    unsigned int VBO;
    std::vector<VertType> vertices;
    std::vector<unsigned int> indices;
    std::vector<float> instanceBufferData;
    glm::vec4 baseColor{glm::vec4(1.0f)};
    Material* material = nullptr;
    unsigned int VAO;

    // constructor
    Mesh() = default;
    Mesh(std::vector<VertType> _vertices, std::vector<unsigned int> _indices = {}, GLenum draw = GL_STATIC_DRAW,
         Material *_material = nullptr, glm::vec4 baseColor_ = glm::vec4(1.0f))
        : vertices{std::move(_vertices)}, indices{std::move(_indices)}, material{_material}, baseColor{baseColor_},
          draw_type{draw}
    {
        if (!indices.size())
        {
            indices.resize(vertices.size());
            for (int i = 0; i < indices.size(); i++)
                indices[i] = i;
        }

        setupMesh();
    }

    // render the mesh
    void Draw(Shader &shader, GLenum format) const
    {
        shader.use();
        if (material)
        {
            Texture **textures = reinterpret_cast<Texture **>(material);

            for (int idx = 0; idx < 4; idx++)
            {
                glActiveTexture(GL_TEXTURE0 + idx);

                auto texture = textures[idx];
                if (texture != nullptr)
                {
                    Texture::Type type = texture->type;
                    std::string name = util::TexTypeToStr(type);
                    shader.setUniform("material." + name, idx);

                    switch (type)
                    {
                    case Texture::Type::CUBEMAP:
                        glBindTexture(GL_TEXTURE_CUBE_MAP, texture->id);
                        glCheckError();
                        break;
                    case Texture::Type::DIFFUSE:
                    case Texture::Type::SPECULAR:
                    case Texture::Type::NORMAL:
                        glBindTexture(GL_TEXTURE_2D, texture->id);
                        glCheckError();
                        break;
                    default:
                        break;
                    }
                }
            }
            shader.setUniform("material.specular", material->specular);
            shader.setUniform("material.ambient", material->ambient);
            shader.setUniform("material.diffuse", material->diffuse);
            glCheckError();
        }
        glActiveTexture(GL_TEXTURE0);

        // draw mesh
        glBindVertexArray(VAO);
        glDrawElements(format, indices.size(), GL_UNSIGNED_INT, 0);

        glBindVertexArray(0);
        glActiveTexture(GL_TEXTURE0);

        glCheckError();
    }

    void updateVertices()
    {
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(pkr::StaticVertex), vertices.data());
    }

  private:
    // render data
    unsigned int EBO, instanceBuffer;
    GLenum draw_type = GL_STATIC_DRAW;
    void setupMesh();

    // initializes all the buffer objects/arrays
};
} // namespace pkr
