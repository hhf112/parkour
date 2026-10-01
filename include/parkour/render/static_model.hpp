#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <parkour/basic_types.hpp>
#include <parkour/hitbox.hpp>
#include <parkour/render/mesh.hpp>
#include <parkour/shader.hpp>

#include <string>
#include <vector>

class StaticModel
{
  public:
    std::string name;
    std::vector<Mesh<StaticVertex>> Meshes;
    Hitbox Bounds;
    std::string directory;
    bool gammaCorrection = false;

    StaticModel() = default;
    StaticModel(const std::vector<Mesh<StaticVertex>> &meshes) : Meshes{std::move(meshes)} {}

    void Draw(Shader &shader, GLenum format = GL_TRIANGLES) const
    {
        for (unsigned int i = 0; i < Meshes.size(); i++)
        {
            Meshes[i].Draw(shader, format);
        }
    }

    void calcBounds()
    {
        glm::vec3 min(std::numeric_limits<float>::max());
        glm::vec3 max(std::numeric_limits<float>::lowest());
        for (auto &mesh : Meshes)
        {
            for (auto &vertice : mesh.vertices)
            {
                min = glm::min(min, vertice.Position);
                max = glm::max(max, vertice.Position);
            }
        }

        Bounds = std::move(Hitbox(min, max));
    }

    const Hitbox &getBounds() const
    {
        return Bounds;
    }

    const std::string &getDirectory()
    {
        return directory;
    }

  private:
};
