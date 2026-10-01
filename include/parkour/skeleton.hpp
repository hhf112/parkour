#pragma once
#include "parkour/basic_types.hpp"
#include "parkour/render/mesh.hpp"

#include <map>
#include <vector>


struct Skeleton
{
    std::string name;
    std::map<std::string, BoneInfo> boneInfoMap;
    std::vector<Mesh<StaticVertex>> bindColliders;
    std::vector<Mesh<StaticVertex>> posedColliders;
    int boneCounter = 0;
};
