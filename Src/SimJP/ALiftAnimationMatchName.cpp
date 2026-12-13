// ALiftAnimation: whether an animation name is one of the lift's two.
#include "ALiftAnimation.h"
#include "TCString.h"

bool ALiftAnimation::DoesMatchAnimationName(const Toshi::TCString& name)
{
    if (name.CompareNoCase(m_oRaiseAnimation.GetCString(), -1) == 0)
        return true;
    if (name.CompareNoCase(m_oLowerAnimation.GetCString(), -1) == 0)
        return true;
    return false;
}
