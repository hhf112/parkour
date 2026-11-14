#pragma once

#include "src/const.hpp"
#include "engine/3d/model.hpp"
#include "engine/shader.hpp"
#include <engine/camera/camera.hpp>

namespace pkr
{
Camera::Camera(glm::vec3 position, glm::vec3 worldUp, float yaw, float pitch)
    : pos{position}, m_worldup{worldUp}, m_yaw{yaw}, m_pitch{pitch}, m_front(glm::vec3(0.0f, 0.0f, -1.0f))
{
    updateCameraVectors();
}

void Camera::ProcessKeyboard(mvmt direction, float deltaTime)
{
    float velocity = speed * deltaTime;
    if (direction == mvmt::FORWARD)
        pos += m_front * velocity;
    if (direction == mvmt::BACKWARD)
        pos -= m_front * velocity;
    if (direction == mvmt::LEFT)
        pos -= m_right * velocity;
    if (direction == mvmt::RIGHT)
        pos += m_right * velocity;
    if (direction == mvmt::UP)
        pos += glm::vec3(0.0f, 1.0f, 0.0f) * velocity;
}

void Camera::ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainm_pitch)
{
    xoffset *= sens;
    yoffset *= sens;

    m_yaw += xoffset;
    m_pitch += yoffset;

    if (constrainm_pitch)
    {
        if (m_pitch > 89.0f)
            m_pitch = 89.0f;
        if (m_pitch < -89.0f)
            m_pitch = -89.0f;
    }

    updateCameraVectors();
}

void Camera::ProcessMouseScroll(float yoffset)
{
    zoom -= (float)yoffset * 5.0f;
    if (zoom > 100.0f)
        zoom = 100.0f;

    updateCameraVectors();
}

void Camera::updateCameraVectors()
{
    glm::vec3 front;
    front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    front.y = sin(glm::radians(m_pitch));
    front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    m_front = glm::normalize(front);
    m_right = glm::normalize(glm::cross(m_front, m_worldup));

    m_up = glm::normalize(glm::cross(m_right, m_front));

    if (m_target_set)
    {
        pos = m_target - (tps.radius + zoom) * m_front;
    }
}

void Camera::updateTarget(const glm::vec3 &position)
{
    m_target = position;
    m_target_set = true;
    updateCameraVectors();
}

} // namespace pkr
