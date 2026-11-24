
#include "src/actor/actor.hpp"

#include "engine/animation/animator.hpp"
#include "src/const.hpp"
#include "engine/3d/model.hpp"
#include <cmath>

namespace pkr
{

template <>
Actor<StaticModel>::Actor(StaticModel *asset, pkr::RenderContext opts, glm::vec3 pos_, glm::vec3 rot_, glm::vec3 scale_, AnimCycle* dftanim)

    : m_model{asset}, m_bounds{asset->getBounds()}, ropts{std::move(opts)}, pos{pos_}, yaw{rot_.x}, pitch{rot_.y},
      roll{rot_.z}, scale{scale_}

{
    camera.updateTarget(pos + glm::vec3(0.0f, pkr::dft_pheight, 0.0f));
    updateUnitVecs();
}

template <>
Actor<RiggedModel>::Actor(RiggedModel *asset, pkr::RenderContext opts, glm::vec3 pos_, glm::vec3 rot_, glm::vec3 scale_,
                          AnimCycle *dftanim)

    : m_model{asset}, m_bounds{asset->getBounds()}, ropts{std::move(opts)}, pos{pos_}, yaw{rot_.x}, pitch{rot_.y},
      roll{rot_.z}, scale{scale_}, animator{new Animator(dftanim)}

{
    camera.updateTarget(pos + glm::vec3(0.0f, pkr::dft_pheight, 0.0f));
    updateUnitVecs();
}

template <> void Actor<RiggedModel>::useMvmtKey(glm::vec3 dir, float dt)
{
	assert(this->m_model->rig->str2cid.contains("run_forward"));
	CID run = this->m_model->rig->str2cid["run_forward"];

    using pkr::mvmt;
    float v = speed * dt;

    switch (static_cast<int32_t>(dir.y))
    {
    case 0:
        animator->playCycle(&this->m_model->rig->cycles[run]);

        turnFace(dir);
        translate(dir * v);
        break;
    default:
        break;
    }
    camera.updateTarget(pos + glm::vec3(0.f, dft_pheight, 0.f));
}

template <> void Actor<StaticModel>::useMvmtKey(glm::vec3 dir, float dt)
{
    using namespace pkr;
    float v = speed * dt;
    translate(dir * v);
    camera.updateTarget(pos + glm::vec3(0.f, dft_pheight, 0.f));
}

class Solution
{
  public:
    long long maxAlternatingSum(std::vector<int> &nums)
    {
        using namespace std;

        sort(nums.begin(), nums.end(), [](int &a, int &b) { return abs(a) > abs(b); });

        int64_t sum = 0;
        int32_t n = nums.size();
        int i = 0, j = n - 1;
        while (i < j)
        {
            sum += 1LL * nums[i] * nums[i] - nums[j] * nums[j];
            ++i, ++j;
        }
        while (i > j)
            sum += nums[n / 2] * nums[n / 2];

        return sum;
    }
};
} // namespace pkr
