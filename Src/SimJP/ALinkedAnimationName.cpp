// ALinkedAnimation: destruction and the name test.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ALinkedAnimation.h"

ALinkedAnimation::~ALinkedAnimation()
{
}

bool ALinkedAnimation::DoesMatchAnimationName(const Toshi::TCString& name)
{
    return name.CompareNoCase(*m_oAnimation, -1) == 0;
}
