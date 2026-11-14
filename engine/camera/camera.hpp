#pragma once

#include "glm/ext/matrix_transform.hpp"
#include "src/const.hpp"
#include "engine/shader.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace pkr
{


class Camera
{
  public:
    struct sphere
    {
        float radius = 0.6 * pkr::dft_pheight;
    };
    sphere tps;

    glm::vec3 pos{1.0f};
    float speed{pkr::dft_walkspeed};
    float sens{pkr::dft_sens};
    float zoom = 0.0f;

    Camera()
    {
        updateCameraVectors();
    }

    Camera(glm::vec3 position, glm::vec3 worldUp, float yaw, float pitch);

    glm::mat4 GetViewMatrix()
    {
        if (!m_target_set)
            return glm::lookAt(pos, pos + m_front, m_up);
        else
            return glm::lookAt(pos, m_target, m_up);
    }

    void ProcessKeyboard(mvmt direction, float deltaTime);
    void ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch = true);
    void ProcessMouseScroll(float yoffset);

    void updateCameraVectors();
    void updateTarget(const glm::vec3 &position);

    const glm::vec3 &getFront()
    {
        return m_front;
    }
    const glm::vec3 &getUp()
    {
        return m_up;
    }
    const glm::vec3 &getRight()
    {
        return m_right;
    }

    float getYaw()
    {
        return m_yaw;
    }
    float getPitch()
    {
        return m_pitch;
    }

  private:
    glm::vec3 m_front;
    glm::vec3 m_up;
    glm::vec3 m_right;
    glm::vec3 m_worldup{0.0f, 1.0f, 0.0f};
    glm::vec3 m_target;
    bool m_target_set = false;
    float m_yaw{-90.0f};
    float m_pitch{0.0f};

    // calculates the front vector from the Camera's (updated) Euler Angles
};

}
