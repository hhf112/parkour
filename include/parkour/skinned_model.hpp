#pragma once

#include <assimp/Importer.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <nlohmann/json.hpp>

#include <parkour/basic_types.hpp>
#include <parkour/hitbox.hpp>
#include <parkour/mesh.hpp>
#include <parkour/shader.hpp>

#include <string>
#include <vector>

#include "parkour/animation.hpp"
#include "stbi/stb_image.h"

class SkinnedModel
{
  public:
    bool gammaCorrection = false;
    Skeleton *skeleton;
    Hitbox Bounds;
    std::string directory;
    std::vector<Mesh<SkinnedVert>> Meshes;
    std::unordered_map<std::string, Animation> animations;

    SkinnedModel() = default;

    SkinnedModel(const std::vector<Mesh<SkinnedVert>> meshes, Skeleton *skeleton_)
        : Meshes{std::move(meshes)}, skeleton{skeleton_} {};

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

    std::map<std::string, BoneInfo> &GetBoneInfoMap()
    {
        return skeleton->boneInfoMap;
    }

    int GetBoneCount() const
    {
        return skeleton->boneCounter;
    }

    const Hitbox &getBounds() const
    {
        return Bounds;
    }

    const std::string &getDirectory()
    {
        return directory;
    }

    const std::vector<Mesh<SkinnedVert>> &getMeshes() const
    {
        return Meshes;
    }
};
