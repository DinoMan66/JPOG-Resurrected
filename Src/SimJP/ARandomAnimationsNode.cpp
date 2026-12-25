// ARandomAnimations::ARANode: one animation that a unit plays now and then.
#include "ARandomAnimations.h"

ARandomAnimations::ARANode::ARANode(unsigned int animation, OBJECT_ANIM_STATES state, float minTime, float maxTime)
{
    m_fMinTime = minTime;
    m_fMaxTime = maxTime;
    m_uiAnimation = animation;
    m_eState = state;
    ResetTime();
}

ARandomAnimations::ARANode::~ARANode()
{
}

void ARandomAnimations::ARANode::SetNew(unsigned int animation, OBJECT_ANIM_STATES state, float minTime, float maxTime)
{
    m_fMinTime = minTime;
    m_fMaxTime = maxTime;
    m_uiAnimation = animation;
    m_eState = state;
    ResetTime();
}

bool ARandomAnimations::ARANode::IsEqual(unsigned int animation, OBJECT_ANIM_STATES state)
{
    return m_uiAnimation == animation && m_eState == state;
}

void ARandomAnimations::ARANode::SetValues(float minTime, float maxTime)
{
    m_fMinTime = minTime;
    m_fMaxTime = maxTime;
    ResetTime();
}
