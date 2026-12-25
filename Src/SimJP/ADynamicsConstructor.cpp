// ADynamics: the constructor.
#define TVECTOR_IMPLICIT_COPY
#include "ADynamics.h"
#include "AActiveUnit.h"

ADynamics::ADynamics()
    : m_uiFlags(0)
    , m_iState(0)
    , m_oVelocity(Toshi::TVector3::VEC_ZERO)
    , m_fYaw(0.0f)
    , m_fRoll(0.0f)
    , m_oPosition(Toshi::TVector3::VEC_ZERO)
    , m_fCollisionRadius(0.0f)
    , m_fBounceFactor(0.0f)
    , m_fFriction(0.7f)
    , m_fRollSpeedBase(0.0f)
    , m_fYawSpeedBase(0.0f)
    , m_fRollSpeedRatio(0.0f)
    , m_fYawSpeedRatio(0.0f)
    , m_bAtRest(false)
{
    m_oOrientation = Toshi::TQuaternion::IDENTITY;
}
