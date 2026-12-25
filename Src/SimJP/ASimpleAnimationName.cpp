// ASimpleAnimation: the name test.
#include "ASimpleAnimation.h"

bool ASimpleAnimation::DoesMatchAnimationName(const Toshi::TCString& name)
{
    return name.CompareNoCase(*m_oAnimation, -1) == 0;
}
