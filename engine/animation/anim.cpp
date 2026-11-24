#include "assimp/Importer.hpp"
#include "assimp/postprocess.h"
#include "engine/animation/animator.hpp"
#include "engine/animation/rig.hpp"
#include "engine/importer/importer.hpp"

namespace pkr
{

void Animation::ReadHeirarchyData(AssimpNodeData &dest, aiNode *src)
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

void Animation::ReadMissingBones(const aiAnimation *animation, Rig *skeleton)
{
    int size = animation->mNumChannels;

    auto &boneInfoMap = skeleton->boneData;
    int boneCount = skeleton->bone_cnt;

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
Bone *Animation::findBone(const std::string &name)
{
    auto iter =
        std::find_if(m_Bones.begin(), m_Bones.end(), [&](const Bone &Bone) { return Bone.GetBoneName() == name; });
    if (iter == m_Bones.end())
        return nullptr;
    else
        return &(*iter);
}

Animation::Animation(const std::string &animationPath, Rig *skeleton, RID rid) : rig_{skeleton}, id{rid}
{
    rig_ = skeleton;
    Assimp::Importer importer;
    const aiScene *scene = importer.ReadFile(animationPath, aiProcess_Triangulate);
    assert(scene && scene->mRootNode);

    assert(scene->HasAnimations());
    assert(scene->mAnimations[0]);
    auto animation = scene->mAnimations[0];
    m_duration = animation->mDuration;
    m_TicksPerSecond = animation->mTicksPerSecond;
    ReadHeirarchyData(m_RootNode, scene->mRootNode);
    ReadMissingBones(animation, skeleton);
}

Animator::Animator(AnimCycle *dft) : default_cycle{dft}
{
    m_curt = 0.0;
    m_curanim = dft->root->anim;
    m_curdur = m_curanim->getDuration();

    m_curtfm.reserve(100);

    for (int i = 0; i < 100; i++)
        m_curtfm.push_back(glm::mat4(1.0f));
}

void Animator::playCycle(AnimCycle *cycle)
{
    if (cur_cycle == cycle)
        return;

    m_curnode = cycle->root;
    m_curanim = cycle->root->anim;
    m_curdur = 0;
}

void Animator::playNode(AnimNode *node)
{
    if (node == m_curnode)
        return;

    m_curnode = node;
    m_curanim = node->anim;
    m_curdur = m_curanim->getDuration();
    m_curt = 0;
}
void Animator::nextNode()
{

    if (m_looping)
        m_curt = fmod(m_curdur, m_curt);
    else if (next_in_q)
    {
        playNode(next_in_q);
        next_in_q = nullptr;
    }
    else
    {
        playNode(default_cycle->root);
    }
}

void Animator::skip()
{
    if (next_in_q)
    {
        playNode(next_in_q);
        next_in_q = nullptr;
    }
    else
        playNode(default_cycle->root);
}

void Animator::setNext(AnimNode *node)
{
    next_in_q = node;
}

void Animator::updateTime(float dt)
{
    m_dt = dt;
    m_curt += m_curanim->getTPS() * dt;
    if (m_curt > m_curdur)
        nextNode();
    computeTfms(&m_curanim->getRoot(), glm::mat4(1.0f));
}

void Animator::playAnim(Animation *anim)
{

    m_curanim = anim;
    m_curt = 0.0f;
    m_looping = false;
}

void Animator::computeTfms(const AssimpNodeData *node, glm::mat4 p_tfm)
{
    if (!m_curanim)
        return;
    std::string nodeName = node->name;
    glm::mat4 nodeTransform = node->transformation;

    Bone *Bone = m_curanim->findBone(nodeName);

    if (Bone)
    {
        Bone->Update(m_curt);
        nodeTransform = Bone->GetLocalTransform();
    }

    glm::mat4 globalTransformation = p_tfm * nodeTransform;

    auto boneInfoMap = m_curanim->getBoneData();
    auto &b = m_curanim->rig_->bind_vhb;
    auto &p = m_curanim->rig_->posed_vhb;
    if (boneInfoMap.find(nodeName) != boneInfoMap.end())
    {
        int index = boneInfoMap[nodeName].id;
        glm::mat4 offset = boneInfoMap[nodeName].offset;
        m_curtfm[index] = globalTransformation * offset;
        if (index < b.size())
        {
            auto &p_v = p[index].vertices;
            auto &b_v = b[index].vertices;
            for (int vert = 0; vert < b_v.size(); vert++)
            {
                p_v[vert].Position = m_curtfm[index] * glm::vec4(b_v[vert].Position, 1.0f);
            }
        }
    }

    for (int i = 0; i < node->childrenCount; i++)
        computeTfms(&node->children[i], globalTransformation);
}

} // namespace pkr
