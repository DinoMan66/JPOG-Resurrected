// ADynamics: the small rigid body simulation used for tumbling units.
#include "ADynamics.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADynamics)

const Toshi::TQuaternion& ADynamics::CurrentOrientation()
{
    return m_oOrientation;
}

void ADynamics::UseIntegration_RungeKutter()
{
    m_uiFlags |= 4;
    m_uiFlags &= ~2;
}

void ADynamics::UseIntegration_Euler()
{
    m_uiFlags &= ~4;
    m_uiFlags |= 2;
}

void ADynamics::TumbleEffect_EmitDust(bool enable)
{
    if (enable != true)
    {
        m_uiFlags &= ~1;
    }
    else
    {
        m_uiFlags |= 1;
    }
}

void ADynamics::SetYawSpeedToVelocityRatio(const float& value)
{
    m_fYawSpeedRatio = value;
}

void ADynamics::SetRollSpeedToVelocityRatio(const float& value)
{
    m_fRollSpeedRatio = value;
}

void ADynamics::SetYawSpeedBase(const float& value)
{
    m_fYawSpeedBase = value;
}

void ADynamics::SetRollSpeedBase(const float& value)
{
    m_fRollSpeedBase = value;
}

void ADynamics::SetFriction(const float& friction)
{
    m_fFriction = 1.0f - friction;
}

void ADynamics::SetBounceFactor(const float& factor)
{
    m_fBounceFactor = factor;
}

void ADynamics::StartTumbleEffect(const Toshi::TVector3& velocity)
{
    m_oVelocity = velocity;
    m_iState = 1;
}

void ADynamics::SetCollisionRadius(const float& radius)
{
    m_fCollisionRadius = radius;
}

void ADynamics::SetEuler(const float& yaw, const float& roll)
{
    m_fYaw = yaw;
    m_fRoll = roll;
}

void ADynamics::SetCurrentVelocity(const Toshi::TVector3& velocity)
{
    m_oVelocity = velocity;
}

void ADynamics::SetCurrentPosition(const Toshi::TVector3& position)
{
    m_oPosition = position;
}

void ADynamics::SetCurrentOrientation(const Toshi::TQuaternion& orientation)
{
    m_oOrientation = orientation;
}

void ADynamics::Initialise()
{
}

const Toshi::TVector3& ADynamics::CurrentPosition()
{
    return m_oPosition;
}
