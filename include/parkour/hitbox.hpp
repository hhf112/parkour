#pragma once
#include "parkour/basic_types.hpp"
#include "parkour/render/mesh.hpp"
#include <parkour/shader.hpp>

#include <glad/glad.h> // holds all OpenGL type declarations
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Hitbox
{

  public:
    glm::vec3 Min{std::numeric_limits<float>::max()};
    glm::vec3 Max{std::numeric_limits<float>::lowest()};
    glm::vec3 Center;
    float Width;
    float Height;
    float Depth;

    Hitbox() = default;
    Hitbox(glm::vec3 &min, glm::vec3 &max, const glm::mat4 &transform = glm::mat4(1.0f)) : Min{min}, Max{max}
    {
        Height = std::abs(Max.y - Min.y);
        Width = std::abs(Max.x - Min.x);
        Depth = std::abs(Max.z - Min.z);
        Center = glm::vec3(Max.x - Width / 2, Max.y - Height / 2, Max.z - Depth / 2);
    }

    Mesh<StaticVertex> getMesh()
    {
        std::vector<StaticVertex> vertices;
        vertices.reserve(8);

        vertices.emplace_back(
            StaticVertex(glm::vec4(glm::vec3(Min.x, Min.y, Min.z), 1.0))); // 0: Min, Min, Min
        vertices.emplace_back(
            StaticVertex(glm::vec4(glm::vec3(Max.x, Min.y, Min.z), 1.0))); // 1: Max, Min, Min
        vertices.emplace_back(
            StaticVertex(glm::vec4(glm::vec3(Max.x, Max.y, Min.z), 1.0))); // 2: Max, Max, Min
        vertices.emplace_back(
            StaticVertex(glm::vec4(glm::vec3(Min.x, Max.y, Min.z), 1.0))); // 3: Min, Max, Min
        vertices.emplace_back(
            StaticVertex(glm::vec4(glm::vec3(Min.x, Min.y, Max.z), 1.0))); // 4: Min, Min, Max
        vertices.emplace_back(
            StaticVertex(glm::vec4(glm::vec3(Max.x, Min.y, Max.z), 1.0))); // 5: Max, Min, Max
        vertices.emplace_back(
            StaticVertex(glm::vec4(glm::vec3(Max.x, Max.y, Max.z), 1.0))); // 6: Max, Max, Max
        vertices.emplace_back(
            StaticVertex(glm::vec4(glm::vec3(Min.x, Max.y, Max.z), 1.0))); // 7: Min, Max, Max

        std::vector<uint32_t> quads = {
            0, 3, 2, 1, // -Z (back)
            4, 5, 6, 7, // +Z (front)
            0, 4, 7, 3, // -X (left)
            1, 2, 6, 5, // +X (right)
            0, 1, 5, 4, // -Y (bottom)
            3, 7, 6, 2, // +Y (top)
        };
        return Mesh<StaticVertex>(std::move(vertices), std::move(quads));
    }

    void updateWithTransform(const glm::mat4 &transform)
    {
        Min = transform * glm::vec4(Min, 1.0);
        Max = transform * glm::vec4(Max, 1.0);
        Height = std::abs(Max.y - Min.y);
        Width = std::abs(Max.x - Min.x);
        Depth = std::abs(Max.z - Min.z);
    }

    float getHeight() const
    {
        return Height;
    }

    float getWidth() const
    {
        return Width;
    }
    float getDepth() const
    {
        return Depth;
    }
};
