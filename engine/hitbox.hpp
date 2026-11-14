#pragma once
#include "engine/basic_types.hpp"
#include "engine/3d/mesh.hpp"
#include <engine/shader.hpp>

#include <glad/glad.h> // holds all OpenGL type declarations
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace pkr
{

class Hitbox
{

  public:
    glm::vec3 Min{ std::numeric_limits<float>::max () };
    glm::vec3 Max{ std::numeric_limits<float>::lowest () };
    glm::vec3 Center;
    float Width;
    float Height;
    float Depth;

    Hitbox () = default;
    Hitbox (glm::vec3 &min, glm::vec3 &max, const glm::mat4 &transform = glm::mat4 (1.0f)) : Min{ min }, Max{ max }
    {
        Height = std::abs (Max.y - Min.y);
        Width = std::abs (Max.x - Min.x);
        Depth = std::abs (Max.z - Min.z);
        Center = glm::vec3 (Max.x - Width / 2, Max.y - Height / 2, Max.z - Depth / 2);
    }

    Mesh<pkr::StaticVertex>
    getMesh ()
    {
        std::vector<pkr::StaticVertex> vertices;
        vertices.reserve (8);

        vertices.emplace_back (
            pkr::StaticVertex (glm::vec4 (glm::vec3 (Min.x, Min.y, Min.z), 1.0))); // 0: Min, Min, Min
        vertices.emplace_back (
            pkr::StaticVertex (glm::vec4 (glm::vec3 (Max.x, Min.y, Min.z), 1.0))); // 1: Max, Min, Min
        vertices.emplace_back (
            pkr::StaticVertex (glm::vec4 (glm::vec3 (Max.x, Max.y, Min.z), 1.0))); // 2: Max, Max, Min
        vertices.emplace_back (
            pkr::StaticVertex (glm::vec4 (glm::vec3 (Min.x, Max.y, Min.z), 1.0))); // 3: Min, Max, Min
        vertices.emplace_back (
            pkr::StaticVertex (glm::vec4 (glm::vec3 (Min.x, Min.y, Max.z), 1.0))); // 4: Min, Min, Max
        vertices.emplace_back (
            pkr::StaticVertex (glm::vec4 (glm::vec3 (Max.x, Min.y, Max.z), 1.0))); // 5: Max, Min, Max
        vertices.emplace_back (
            pkr::StaticVertex (glm::vec4 (glm::vec3 (Max.x, Max.y, Max.z), 1.0))); // 6: Max, Max, Max
        vertices.emplace_back (
            pkr::StaticVertex (glm::vec4 (glm::vec3 (Min.x, Max.y, Max.z), 1.0))); // 7: Min, Max, Max

        std::vector<uint32_t> quads = {
            0, 1, 1, 2, 2, 3, 3, 0, // back face (-Z)
            4, 5, 5, 6, 6, 7, 7, 4, // front face (+Z)
            0, 4, 1, 5, 2, 6, 3, 7, // connecting edges
        };
        return Mesh<pkr::StaticVertex> (std::move (vertices), std::move (quads), GL_DYNAMIC_DRAW);
    }

    void
    updateWithTransform (const glm::mat4 &transform)
    {
        Min = transform * glm::vec4 (Min, 1.0);
        Max = transform * glm::vec4 (Max, 1.0);
        Height = std::abs (Max.y - Min.y);
        Width = std::abs (Max.x - Min.x);
        Depth = std::abs (Max.z - Min.z);
    }

    float
    getHeight () const
    {
        return Height;
    }

    float
    getWidth () const
    {
        return Width;
    }
    float
    getDepth () const
    {
        return Depth;
    }
};
} // namespace pkr
