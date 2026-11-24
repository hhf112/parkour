#pragma once

#include "glm/ext/vector_float3.hpp"
namespace pkr
{
using RID = size_t;
using CID = int32_t;

const float dft_pheight = 180.0f;
const float dft_fovl = 1000.0f;
const float dft_walkspeed = dft_pheight;
const float dft_sens = 0.1f;

enum mvmt
{
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,
    COUNT,
};


inline glm::vec3 unit_dirs[mvmt::COUNT];
inline glm::vec3 unit_rot[mvmt::COUNT];

} // namespace pkr
