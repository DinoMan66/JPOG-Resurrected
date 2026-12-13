// ADoorAnimation: whether an animation name is one of the door's two.
#include "ADoorAnimation.h"
#include "TCString.h"

bool ADoorAnimation::DoesMatchAnimationName(const Toshi::TCString& name)
{
    if (name.CompareNoCase(m_oRaiseAnimation.GetCString(), -1) == 0)
        return true;
    if (name.CompareNoCase(m_oLowerAnimation.GetCString(), -1) == 0)
        return true;
    return false;
}
