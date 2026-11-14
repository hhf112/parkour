#pragma once

#include "assimp/color4.h"
#include "assimp/matrix4x4.h"
#include "assimp/quaternion.h"
#include "assimp/vector2.h"
#include "assimp/vector3.h"

#include "glm/gtc/type_ptr.hpp"

namespace assimp2glm
{

inline glm::quat quat(aiQuaternion &aiQuat)
{
    return glm::quat(aiQuat.w, aiQuat.x, aiQuat.y, aiQuat.z);
}

inline glm::mat4 mat4(const aiMatrix4x4 &from)
{
    return glm::transpose(glm::make_mat4(&from.a1));
}

inline glm::vec3 vec3(aiVector3D &vec)
{
    glm::vec3 vector;

    vector.x = vec.x;
    vector.y = vec.y;
    vector.z = vec.z;
    return vector;
}

inline glm::vec4 vec4(aiColor4D &vec)
{
    glm::vec4 vector;

    vector.r = vec.r;
    vector.g = vec.g;
    vector.b = vec.b;
    vector.a = vec.a;
    return vector;
}

inline glm::vec2 vec2(aiVector2D &vec)
{
    glm::vec2 vector;

    vector.x = vec.x;
    vector.y = vec.y;
    return vector;
}

} // namespace assimp2glm
