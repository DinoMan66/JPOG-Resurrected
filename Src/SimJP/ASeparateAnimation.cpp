// ASeparateAnimation: an animation played on its own object.
#include "ASeparateAnimation.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASeparateAnimation)

AAnimatableObject* ASeparateAnimation::GetAnimatableObject()
{
    return m_pAnimatableObject;
}

void ASeparateAnimation::Stop()
{
    StopSeparateAnimation(0);
}

void ASeparateAnimation::Play()
{
    PlaySeparateAnimation(0, true);
}
