// AAirSteer: stops all movement.
#include "AAirSteer.h"

void AAirSteer::StopMovement()
{
    m_oVelocity = Toshi::TVector3::VEC_ZERO;
    m_oForce = Toshi::TVector3::VEC_ZERO;
    m_oRotationAccum = Toshi::TVector3::VEC_ZERO;
    m_oRotationalVelocity = Toshi::TVector3::VEC_ZERO;
    m_bRotationArrival = false;
    m_bHandleArrival = false;
    m_fUnk25C = -1.0f;
    m_fUnk260 = 0.0f;
}
