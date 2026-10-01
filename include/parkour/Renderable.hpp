#pragma once

#include "parkour/basic_types.hpp"
#include "parkour/camera.hpp"
#include "parkour/render/static_model.hpp"
#include "parkour/render/rigged_model.hpp"
#include <parkour/const.hpp>
#include <parkour/hitbox.hpp>
#include <parkour/util.hpp>

#include <glad/glad.h>

template <typename ModelType> class Renderable
{

    static_assert(std::is_same_v<ModelType, StaticModel> || std::is_same_v<ModelType, RiggedModel>,
                  "Mesh only accepts StaticModel or SkinnedStaticModel types");

  public:
    Context renderOpts;
    glm::vec3 Position{0.0f};
    glm::vec3 Scale{glm::vec3(1.0f)};
    float Yaw = 0.0f;
    float Pitch = 0.0f;
    float Roll = 0.0f;

    // write player class later
    Camera camera;
    float movementSpeed = 2 * Game::ctrWalkSpeed;
    float mouseSensitivity = Game::mouseSens;

    // constructor
    Renderable()
    {
        camera.updateTarget(Position + glm::vec3(0.0f, Game::PlayerHeight, 0.0f));
        updateUnitVecsFromCamera();
    }
    Renderable(ModelType *asset, Context opts, const glm::mat4 &prefabTfm = glm::mat4(1.0f))
        : mModel{asset}, mBounds{asset->getBounds()}, renderOpts{std::move(opts)}, mLocalTfm{prefabTfm}

    {
        camera.updateTarget(Position + glm::vec3(0.0f, Game::PlayerHeight, 0.0f));
        updateUnitVecsFromCamera();
    }

    void ProcessKeyboard(CameraMovement direction, float deltaTime)
    {
        float velocity = movementSpeed * deltaTime;
        if (direction == FORWARD)
            translate(glm::vec3(0.0f, 0.0f, velocity));
        if (direction == BACKWARD)
            translate(glm::vec3(0.0f, 0.0f, -velocity));
        if (direction == LEFT)
            translate(glm::vec3(-velocity, 0.0f, 0.0f));
        if (direction == RIGHT)
            translate(glm::vec3(velocity, 0.0f, 0.0f));
        if (direction == UP)
            translate(glm::vec3(0.0f, velocity, 0.0f));

        camera.updateTarget(Position + glm::vec3(0.0f, Game::PlayerHeight, 0.0f));
    }

    void ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch)
    {
        camera.ProcessMouseMovement(xoffset, yoffset, constrainPitch);
        updateUnitVecsFromCamera();
    }

    void updateUnitVecsFromCamera()
    {
        mFront = camera.getFront();
        mRight = camera.getRight();
        Yaw = -(camera.getYaw() + 90.0f) + 0.0f;
    }

    glm::mat4 getWorldTfm()
    {
        auto worldTfm = util::getEulerTfm(Position, Scale, glm::vec3(Yaw, Pitch, Roll));

        return worldTfm * mLocalTfm;
    }

    Renderable &translate(const glm::vec3 &vec)
    {
        Position += mRight * vec.x + mUp * vec.y + mFront * vec.z;
        camera.updateTarget(Position + glm::vec3(0.0f, Game::PlayerHeight, 0.0f));

        return *this;
    }

    Renderable &scaleBy(const glm::vec3 &factor)
    {
        Scale *= factor;
        return *this;
    }

    ModelType *getModel()
    {
        return mModel;
    }

    Hitbox getBounds()
    {
        return mBounds;
    }

    float getHeight() const
    {
        return mBounds.getHeight();
    }

    float getWidth() const
    {
        return mBounds.getWidth();
    }
    float getDepth() const
    {
        return mBounds.getDepth();
    }

    const std::vector<Mesh<StaticVertex>> &getLineMeshes()
    {
        return mLineMeshes;
    }

  private:
    std::vector<Mesh<StaticVertex>> mLineMeshes;
    ModelType *mModel = nullptr;

    Hitbox mBounds;
    glm::mat4 mLocalTfm{glm::mat4(1.0f)};
    glm::vec3 mFront{0.0, 0.0, -1.0};
    glm::vec3 mUp{0.0f, 1.0f, 0.0f};
    glm::vec3 mRight{1.0, 0.0, 0.0};
};
