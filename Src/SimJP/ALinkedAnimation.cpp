// ALinkedAnimation: an animation linked to a unit.
#include "ALinkedAnimation.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ALinkedAnimation)

bool ALinkedAnimation::CanPathUserEnter(AUnit& unit, int entrance)
{
    return true;
}

bool ALinkedAnimation::CanPathUserExit(AUnit& unit, int exit)
{
    return !IsAnimationPlaying(m_oAnimation);
}
