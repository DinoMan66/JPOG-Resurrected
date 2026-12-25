// ACameraMove::Camera: the direction.
#include "ACameraMove.h"

void ACameraMove::Camera::SetFacing(const Toshi::TVector3& direction)
{
    m_oFacing.SetVectorDirection(direction, Toshi::TQuaternion::VEC3_ZERO_ROTATION);
}
