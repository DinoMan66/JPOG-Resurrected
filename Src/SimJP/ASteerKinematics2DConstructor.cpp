// ASteerKinematics2D: the constructor.
#include "ASteerKinematics2D.h"

ASteerKinematics2D::ASteerKinematics2D()
    : m_oFacing(Toshi::TVector3::VEC_POSX), m_fSpeed(0.0f), m_fDesiredSpeed(0.0f), m_fRemainingDelta(0.0f), m_ucFlags(1), m_fSeekOffset(0.0f)
    , m_oSeekTarget(Toshi::TVector3::VEC_ZERO)
{
}
