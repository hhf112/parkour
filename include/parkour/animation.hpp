#pragma once

#include "parkour/assimp2glm.hpp"
#include "parkour/basic_types.hpp"
#include "parkour/bone.hpp"
#include "parkour/skeleton.hpp"

#include "assimp/Importer.hpp"
#include "assimp/postprocess.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <map>
#include <string>


struct AssimpNodeData
{
    glm::mat4 transformation;
    std::string name;
    int childrenCount;
    std::vector<AssimpNodeData> children;
};

class Animation
{
  public:
    Skeleton *m_Skeleton = nullptr;
    Animation() = default;

    Animation(const std::string &animationPath, Skeleton *skeleton)
    {
        m_Skeleton = skeleton;
        Assimp::Importer importer;
        const aiScene *scene = importer.ReadFile(animationPath, aiProcess_Triangulate);
        assert(scene && scene->mRootNode);

        assert(scene->HasAnimations());
        assert(scene->mAnimations[0]);
        auto animation = scene->mAnimations[0];
        m_Duration = animation->mDuration;
        m_TicksPerSecond = animation->mTicksPerSecond;
        ReadHeirarchyData(m_RootNode, scene->mRootNode);
        ReadMissingBones(animation, skeleton);
    }

    ~Animation() {}

    Bone *FindBone(const std::string &name)
    {
        auto iter =
            std::find_if(m_Bones.begin(), m_Bones.end(), [&](const Bone &Bone) { return Bone.GetBoneName() == name; });
        if (iter == m_Bones.end())
            return nullptr;
        else
            return &(*iter);
    }

    inline float GetTicksPerSecond() const
    {
        return m_TicksPerSecond;
    }

    inline float GetDuration() const
    {
        return m_Duration;
    }

    inline const AssimpNodeData &GetRootNode()
    {
        return m_RootNode;
    }

    inline const std::map<std::string, BoneInfo> &GetBoneIDMap()
    {
        return m_BoneInfoMap;
    }

  private:
    void ReadMissingBones(const aiAnimation *animation, Skeleton *skeleton)
    {
        int size = animation->mNumChannels;

        auto &boneInfoMap = skeleton->boneInfoMap;
        int boneCount = skeleton->boneCounter;

        for (int i = 0; i < size; i++)
        {
            auto channel = animation->mChannels[i];
            std::string boneName = channel->mNodeName.data;

            if (boneInfoMap.find(boneName) == boneInfoMap.end())
            {
                boneInfoMap[boneName].id = boneCount;
                boneCount++;
            }
            m_Bones.push_back(Bone(channel->mNodeName.data, boneInfoMap[channel->mNodeName.data].id, channel));
        }

        m_BoneInfoMap = boneInfoMap;
    }

    void ReadHeirarchyData(AssimpNodeData &dest, aiNode *src)
    {
        assert(src);

        dest.name = src->mName.data;
        dest.transformation = assimp2glm::mat4(src->mTransformation);
        dest.childrenCount = src->mNumChildren;

        for (int i = 0; i < src->mNumChildren; i++)
        {
            AssimpNodeData newData;
            ReadHeirarchyData(newData, src->mChildren[i]);
            dest.children.push_back(newData);
        }
    }

    float m_Duration = -1.0f;
    int m_TicksPerSecond = -1;
    std::vector<Bone> m_Bones;
    AssimpNodeData m_RootNode;
    std::map<std::string, BoneInfo> m_BoneInfoMap;
};
