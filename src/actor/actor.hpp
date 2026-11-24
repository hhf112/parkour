#pragma once

#include "engine/animation/animator.hpp"
#include "engine/basic_types.hpp"
#include "engine/camera/camera.hpp"
#include "engine/3d/model.hpp"
#include "engine/3d/model.hpp"
#include <cassert>
#include <src/const.hpp>
#include <engine/hitbox.hpp>
#include <engine/util.hpp>

#include <glad/glad.h>
#include <vector>

namespace pkr
{

template <typename model_t> class Actor
{

    static_assert(std::is_same_v<model_t, StaticModel> || std::is_same_v<model_t, RiggedModel>,
                  "Mesh only accepts StaticModel or SkinnedStaticModel types");

  public:
    pkr::RenderContext ropts;
    glm::vec3 pos{0.0f};
    glm::vec3 scale{1.0f};
    float yaw = 0.0f;
    float pitch = 0.0f;
    float roll = 0.0f;

    std::unique_ptr<Animator> animator = nullptr;
    Camera camera;
    float speed = 2 * pkr::dft_walkspeed;
    float sens = pkr::dft_sens;

    // constructor

	Actor() = default;
    Actor(model_t *asset, pkr::RenderContext opts, glm::vec3 pos_, glm::vec3 rot_, glm::vec3 scale_,
          AnimCycle *dft = nullptr);

    glm::mat4 getWorldTfm();

    void useMvmtKey(glm::vec3 dir, float dt);
    void useMouse(float xoffset, float yoffset, GLboolean constrainPitch);
    Actor &turnFace(glm::vec3 dir);
    Actor &translate(const glm::vec3 &vec);
    Actor &scaleBy(const glm::vec3 &factor);
    Actor &rotate(glm::vec3 euler);

    void updateUnitVecs();

  private:
    std::vector<Mesh<pkr::StaticVertex>> m_line_meshes;
    model_t *m_model = nullptr;

    Hitbox m_bounds;
    glm::mat4 m_loc_tfm{glm::mat4(1.0f)};
    glm::vec3 m_front{0.0, 0.0, -1.0};
    glm::vec3 m_up{0.0f, 1.0f, 0.0f};
    glm::vec3 m_worldup{0.0f, 1.0f, 0.0f};
    glm::vec3 m_right{1.0, 0.0, 0.0};

  public:
    model_t *getModel()
    {
        return m_model;
    }

    Hitbox getBounds()
    {
        return m_bounds;
    }

    float getHeight() const
    {
        return m_bounds.getHeight();
    }

    float getWidth() const
    {
        return m_bounds.getWidth();
    }
    float getDepth() const
    {
        return m_bounds.getDepth();
    }

    const std::vector<Mesh<pkr::StaticVertex>> &getLineMeshes()
    {
        return m_line_meshes;
    }

    glm::vec3 getFront()
    {
        return m_front;
    }
};
} // namespace pkr

#include "src/actor/actor.inl"
