#pragma once
#include "src/actor/actor.hpp"

namespace pkr
{

template <typename model_t> void Actor<model_t>::useMouse(float xoffset, float yoffset, GLboolean constrainPitch)
{
    camera.ProcessMouseMovement(xoffset, yoffset, constrainPitch);
    updateUnitVecs();
}

template <typename model_t> glm::mat4 Actor<model_t>::getWorldTfm()
{
    auto worldTfm = pkr::util::getEulerTfm(pos, scale, glm::vec3(yaw, pitch, roll));
    return worldTfm;
}

template <typename model_t> Actor<model_t> &Actor<model_t>::turnFace(glm::vec3 dir)
{
    dir = normalize(dir);
    glm::vec3 f, r;
    if (!util::projectOnPlane(camera.getFront(), m_up, f))
        util::projectOnPlane(camera.getUp(), m_up, f);
    util::projectOnPlane(camera.getRight(), m_up, r);

    glm::vec3 dir_csp = f * dir.z + r * dir.x;
    float angle = std::atan2(glm::dot(glm::cross(m_front, dir_csp), m_up), glm::dot(m_front, dir_csp));
    rotate({glm::degrees(angle), 0.f, 0.f});

    return *this;
}

template <typename model_t> Actor<model_t> &Actor<model_t>::translate(const glm::vec3 &vec)
{
    glm::vec3 f, r;
    if (!util::projectOnPlane(camera.getFront(), m_up, f))
        util::projectOnPlane(camera.getUp(), m_up, f);
    util::projectOnPlane(camera.getRight(), m_up, r);

    pos += r * vec.x + m_up * vec.y + f * vec.z;
    camera.updateTarget(pos + glm::vec3(0.0f, pkr::dft_pheight, 0.0f));

    return *this;
}

template <typename model_t> Actor<model_t> &Actor<model_t>::scaleBy(const glm::vec3 &factor)
{
    scale *= factor;
    return *this;
}

template <typename model_t> void Actor<model_t>::updateUnitVecs()
{
    glm::vec3 front;
    front.x = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    m_front = glm::normalize(front);
    m_right = glm::normalize(glm::cross(m_front, m_worldup));
}

template <typename model_t> Actor<model_t> &Actor<model_t>::rotate(glm::vec3 euler)
{
    yaw += fmod(euler.x, 360);
    pitch += euler.y;
    roll += euler.z;
    updateUnitVecs();
    return *this;
}
} // namespace pkr
