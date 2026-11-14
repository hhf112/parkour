#pragma once

#include "engine/animation/bone.hpp"
#include "engine/basic_types.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <map>
#include <string>

namespace pkr
{

struct AssimpNodeData
{
    glm::mat4 transformation;
    std::string name;
    int childrenCount;
    std::vector<AssimpNodeData> children;
};

class Rig;
class Animation
{
  public:
    Rig *rig_ = nullptr;
    RID id;
    Animation() = default;

    Animation(const std::string &animationPath, Rig *skeleton, std::string name = std::string());

    ~Animation() {}

    inline float getTPS() const
    {
        return m_TicksPerSecond;
    }

    inline float getDuration() const
    {
        return m_duration;
    }

    inline const AssimpNodeData &getRoot()
    {
        return m_RootNode;
    }

    inline const std::map<std::string, pkr::BoneInfo> &getBoneData()
    {
        return m_BoneInfoMap;
    }

    Bone *findBone(const std::string &name);

  private:
    void ReadMissingBones(const aiAnimation *animation, Rig *skeleton);
    void ReadHeirarchyData(AssimpNodeData &dest, aiNode *src);

    float m_duration = 0.0f;
    int m_TicksPerSecond = 0;
    std::vector<Bone> m_Bones;
    AssimpNodeData m_RootNode;
    std::map<std::string, pkr::BoneInfo> m_BoneInfoMap;
};

} // namespace pkr
