#pragma once

#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/ext/vector_float4.hpp"
#include <nlohmann/json.hpp>
#include <vector>

namespace json2glm
{

inline glm::vec3 vec3(nlohmann::json &j)
{
    if (!j.is_array())
        return glm::vec3();
    return glm::vec3(j[0].get<float>(), j[1].get<float>(), j[2].get<float>());
}

inline std::vector<glm::vec4> vecvec4(nlohmann::json &j)
{
    if (!j.is_array())
        return {};
    int n = j.size();
    std::vector<glm::vec4> vec4s;
    vec4s.reserve(n / 4);

    for (int i = 0; i + 3 < n; i += 4)
        vec4s.emplace_back(j[i].get<float>(), j[i + 1].get<float>(), j[i + 2].get<float>(), j[i + 3].get<float>());

    return vec4s;
}
inline std::vector<glm::vec3> vecvec3(nlohmann::json &j)
{
    if (!j.is_array())
        return {};
    int n = j.size();
    std::vector<glm::vec3> vec3s;
    vec3s.reserve(n / 3);

    for (int i = 0; i + 2 < n; i += 3)
        vec3s.emplace_back(j[i].get<float>(), j[i + 1].get<float>(), j[i + 2].get<float>());

    return vec3s;
}

inline std::vector<glm::vec2> vecvec2(nlohmann::json &j)
{
    if (!j.is_array())
        return {};
    int n = j.size();
    std::vector<glm::vec2> vec2s;
    vec2s.reserve(n / 2);

    for (int i = 0; i + 1 < n; i += 2)
        vec2s.emplace_back(j[i].get<float>(), j[i + 1].get<float>());

    return vec2s;
}

}; // namespace json2glm
