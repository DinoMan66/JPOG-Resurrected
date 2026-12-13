// ALiftAnimation: the animation of a lift.
#include "ALiftAnimation.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ALiftAnimation)

void ALiftAnimation::PathUserExit(AUnit& unit, int exit)
{
}

bool ALiftAnimation::IsFinishedLowering() const
{
    return !IsAnimationPlaying(m_oLowerAnimation);
}

bool ALiftAnimation::IsFinishedRaising() const
{
    return !IsAnimationPlaying(m_oRaiseAnimation);
}

bool ALiftAnimation::DoesSerialise()
{
    return true;
}
