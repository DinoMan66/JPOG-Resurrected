// AActionPoint: a place where a unit can act.
#include "AActionPoint.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AActionPoint)

float AActionPoint::GetMaxApproachAngle() const
{
    return m_fMaxApproachAngle;
}

const Toshi::TVector3& AActionPoint::GetRelativePos() const
{
    return m_oRelativePos;
}

void AActionPoint::SetAction(OBJECT_ANIM_STATES state, bool valid)
{
    m_uiValidActions |= valid << state;
}

bool AActionPoint::IsActionValid(OBJECT_ANIM_STATES state) const
{
    return (m_uiValidActions & (1 << state)) != 0;
}

void AActionPoint::GetApproachDirection(Toshi::TVector3& direction) const
{
    Toshi::TQuaternion::RotateVector(direction, m_oRotation, Toshi::TQuaternion::VEC3_ZERO_ROTATION);
}
