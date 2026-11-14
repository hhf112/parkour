#pragma once

#include <assimp/Importer.hpp>

#include <engine/basic_types.hpp>
#include <engine/hitbox.hpp>
#include "engine/3d/mesh.hpp"
#include <engine/shader.hpp>

#include <string>

#include "engine/animation/rig.hpp"
#include "stbi/stb_image.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <nlohmann/json.hpp>

namespace pkr
{
class RiggedModel
{
  public:
    Hitbox bounds;
    std::vector<Mesh<RiggedVertex>> meshes;
    Rig *rig;
    bool gammaCorrection = false;

    RiggedModel() = default;

    RiggedModel(const std::vector<Mesh<RiggedVertex>> meshes, Rig *skeleton_)
        : meshes{std::move(meshes)}, rig{skeleton_} {};

	Hitbox getBounds(){
		return rig->bounds;
	}

};

class StaticModel
{
  public:
    std::string name;
    std::vector<Mesh<StaticVertex>> meshes;
    Hitbox bounds;
    std::string directory;
    bool gammaCorrection = false;

    StaticModel() = default;
    StaticModel(const std::vector<Mesh<StaticVertex>> &meshes) : meshes{std::move(meshes)} {}

    void Draw(Shader &shader, GLenum format = GL_TRIANGLES) const
    {
        for (unsigned int i = 0; i < meshes.size(); i++)
        {
            meshes[i].Draw(shader, format);
        }
    }

    void calcBounds()
    {
        glm::vec3 min(std::numeric_limits<float>::max());
        glm::vec3 max(std::numeric_limits<float>::lowest());
        for (auto &mesh : meshes)
        {
            for (auto &vertice : mesh.vertices)
            {
                min = glm::min(min, vertice.Position);
                max = glm::max(max, vertice.Position);
            }
        }

        bounds = std::move(Hitbox(min, max));
    }

    const Hitbox &getBounds() const
    {
        return bounds;
    }

    const std::string &getDirectory()
    {
        return directory;
    }

  private:
};
} // namespace pkr
