#pragma once
#include "engine/animation/animation.hpp"
#include "engine/animation/animator.hpp"
#include "engine/basic_types.hpp"
#include "src/const.hpp"
#include "engine/hitbox.hpp"
#include "engine/3d/mesh.hpp"

#include <map>
#include <vector>

namespace pkr
{

struct Rig
{
    std::map<std::string, BoneInfo> boneData;
    std::map<std::string, Bone> bones;
    std::vector<Mesh<StaticVertex>> bind_vhb;
    std::vector<Mesh<StaticVertex>> posed_vhb;
    std::unordered_map<RID, Animation> anims;
    std::unordered_map<RID, AnimCycle> cycles;
    Hitbox bounds;
    RID id;
    int bone_cnt = 0;

    void calcVHBBounds(std::vector<Mesh<StaticVertex>> vhb)
    {
        glm::vec3 min(std::numeric_limits<float>::max());
        glm::vec3 max(std::numeric_limits<float>::lowest());
        for (auto &mesh : vhb)
        {
            for (auto &vertice : mesh.vertices)
            {
                min = glm::min(min, vertice.Position);
                max = glm::max(max, vertice.Position);
            }
        }

        bounds = std::move(Hitbox(min, max));
    }

    std::map<std::string, pkr::BoneInfo> &getBones()
    {
        return this->boneData;
    }

    int getBoneCnt() const
    {
        return this->bone_cnt;
    }

};

} // namespace pkr
