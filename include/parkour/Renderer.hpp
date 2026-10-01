#pragma once
#include "parkour/animator.hpp"
#include <parkour/renderable.hpp>

class Renderer
{
  public:
	Animator* animator = nullptr;
	glm::mat4 view;
	glm::mat4 projection;

    void Draw(Renderable<RiggedModel> &r);
    void Draw(Renderable<StaticModel> &r);
};
