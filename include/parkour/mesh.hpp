#pragma once

#include "parkour/basic_types.hpp"
#include <parkour/hitbox.hpp>
#include <parkour/shader.hpp>
#include <parkour/util.hpp>

#include <glad/glad.h> // holds all OpenGL type declarations
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>

#define MAX_BONE_INFLUENCE 4

template <typename VertType> class Mesh
{
    static_assert(std::is_same_v<VertType, SkeletalVert> || std::is_same_v<VertType, SkinnedVert>,
                  "Mesh only accepts SkeletalVert or SkinnedVert types");

  public:
    // mesh Data
    std::vector<VertType> vertices;
    std::vector<unsigned int> indices;
    std::vector<float> instanceBufferData;
    glm::vec4 baseColor{glm::vec4(1.0f)};
    std::shared_ptr<Material> material = nullptr;
    unsigned int VAO;

    // constructor
    Mesh() = default;
    Mesh(std::vector<VertType> _vertices, std::vector<unsigned int> _indices, std::shared_ptr<Material> _material,
         glm::vec4 baseColor_ = glm::vec4(1.0f))
        : vertices{std::move(_vertices)}, indices{std::move(_indices)}, material{_material}, baseColor{baseColor_}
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
    void Draw(Shader &shader, GLenum format = GL_TRIANGLES) const
    {
        shader.use();
        if (material)
        {
            Texture **textures = reinterpret_cast<Texture **>(material.get());

            for (int idx = 0; idx < 4; idx++)
            {
                glActiveTexture(GL_TEXTURE0 + idx);
                glCheckError();

                auto texture = textures[idx];
                if (texture != nullptr)
                {
                    TextureType type = texture->type;
                    std::string name = util::TexTypeToStr(type);
                    shader.setUniform("material." + name, idx);

                    switch (type)
                    {
                    case TextureType::CUBEMAP:
                        glBindTexture(GL_TEXTURE_CUBE_MAP, texture->id);
                        glCheckError();
                        break;
                    case TextureType::DIFFUSE:
                    case TextureType::SPECULAR:
                    case TextureType::NORMAL:
                        glBindTexture(GL_TEXTURE_2D, texture->id);
                        glCheckError();
                        break;
                    default:
                        break;
                    }
                }
            }
            shader.setUniform("material.shine", material->spec);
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

  private:
    // render data
    unsigned int VBO, EBO, instanceBuffer;

    // initializes all the buffer objects/arrays
    void setupMesh();
};
