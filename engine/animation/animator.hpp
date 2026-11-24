#pragma once
#include "engine/animation/animation.hpp"
#include <vector>

namespace pkr
{

struct AnimNode
{
    Animation *anim = nullptr;
    AnimNode *next = nullptr;
	bool interrupt = false;
	bool loop = false;
};

struct AnimCycle
{
    AnimNode *root;
	CID id;
    bool loop = true;
    bool interrupt = true;
};

class Animator
{

  public:
	AnimCycle* default_cycle;
	AnimCycle* cur_cycle;

    Animator(AnimCycle* dft);
    void playCycle(AnimCycle *cycle);
	void playNode(AnimNode* node);
    void playAnim(Animation *anim);
    void updateTime(float dt);
    void computeTfms(const AssimpNodeData *node, glm::mat4 p_tfm);
    void nextNode();
    void skip();
    void setNext(AnimNode *node);

  private:
    AnimNode *m_curnode = nullptr;
    Animation *m_curanim = nullptr;
    AnimNode *next_in_q;
    std::vector<glm::mat4> m_curtfm;
    float m_curt = 0.0f;
    float m_curdur = 0.0f;
    float m_dt = 0.0f;
    bool m_looping = false;

  public:
    std::vector<glm::mat4> getTfms()
    {
        return m_curtfm;
    }

    void loop()
    {
        m_looping = true;
    }

    void rewind()
    {
        m_curt = 0;
    }
};
} // namespace pkr
