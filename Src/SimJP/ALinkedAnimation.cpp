// ALinkedAnimation: an animation linked to a unit.
#include "ALinkedAnimation.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ALinkedAnimation)

ALinkedAnimation::ALinkedAnimation()
    : m_ucFlags(false),
      m_fEndWaitPeriod(0.0f),
      m_fUnk1C(-1.0f)
{
}

bool ALinkedAnimation::CanPathUserEnter(AUnit& unit, int entrance)
{
    return true;
}

bool ALinkedAnimation::CanPathUserExit(AUnit& unit, int exit)
{
    return !IsAnimationPlaying(m_oAnimation);
}
