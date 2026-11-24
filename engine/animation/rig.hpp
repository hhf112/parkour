#pragma once
#include "engine/3d/mesh.hpp"
#include "engine/animation/animation.hpp"
#include "engine/animation/animator.hpp"
#include "engine/basic_types.hpp"
#include "engine/hitbox.hpp"
#include "src/const.hpp"

#include <map>
#include <vector>

namespace pkr
{
using CID = int32_t;

struct Rig
{
    std::map<std::string, BoneInfo> boneData;
    std::map<std::string, Bone> bones;
    std::vector<Mesh<StaticVertex>> bind_vhb;
    std::vector<Mesh<StaticVertex>> posed_vhb;
    std::unordered_map<std::string, CID> str2cid;
    std::unordered_map<CID, AnimCycle> cycles;
    Hitbox bounds;
    int bone_cnt = 0;
    CID new_cid = 0;
    RID rid;

	Rig() = default;
    Rig(RID id) : rid{id} {}

    AnimCycle *newCycle(const std::string &name)
    {
        str2cid[name] = new_cid;
        cycles[str2cid[name]] = AnimCycle{.id = new_cid};
        ++new_cid;
        return &cycles[str2cid[name]];
    }

	 bool cycle_exists(const std::string& str){
		return str2cid.contains(str);
	}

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
