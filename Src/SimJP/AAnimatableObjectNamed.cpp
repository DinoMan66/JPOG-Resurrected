// AAnimatableObject: named animations.
#include "AAnimatableObject.h"
#include "AAnimationRef.h"

void AAnimatableObject::StopAnim(const ANamedAnimation& startAnim, const ANamedAnimation& loopAnim)
{
    if (startAnim.m_iState != 0x32)
    {
        StopAnimLinked(static_cast<OBJECT_ANIM_STATES>(startAnim.m_iState), startAnim.m_oName, loopAnim.m_oName, false);
    }
}

void AAnimatableObject::StopAnimUsingStartAnim(const ANamedAnimation& startAnim, const ANamedAnimation& endAnim)
{
    if (startAnim.m_iState != 0x32)
    {
        Toshi::TCString loopName(startAnim.GetLoopNameFromStartName());
        StopAnimLinked(static_cast<OBJECT_ANIM_STATES>(startAnim.m_iState), loopName, endAnim.m_oName, false);
    }
}
