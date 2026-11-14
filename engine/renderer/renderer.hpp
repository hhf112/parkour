#pragma once
#include "engine/3d/model.hpp"
#include "engine/animation/animator.hpp"
#include <src/actor/actor.hpp>

namespace pkr
{

class Renderer
{
  public:
    Animator *animator = nullptr;
    glm::mat4 view;
    glm::mat4 projection;

    void Draw(Actor<RiggedModel> &r);
    void Draw(Actor<StaticModel> &r);
};
} // namespace pkr
