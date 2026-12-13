// ADynamicsSteer: steering driven by the physics simulation.
#include "ADynamicsSteer.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADynamicsSteer)

ADynamicsSteer::~ADynamicsSteer()
{
}

bool ADynamicsSteer::IsAtRest()
{
    return m_oDynamics.IsAtRest();
}

void ADynamicsSteer::SetFriction(float friction)
{
    m_oDynamics.SetFriction(friction);
}

void ADynamicsSteer::SetBounceFactor(float factor)
{
    m_oDynamics.SetBounceFactor(factor);
}

void ADynamicsSteer::SetYawSpeedRatio(float ratio)
{
    m_oDynamics.SetYawSpeedToVelocityRatio(ratio);
}

void ADynamicsSteer::SetRollSpeedRatio(float ratio)
{
    m_oDynamics.SetRollSpeedToVelocityRatio(ratio);
}

void ADynamicsSteer::SetYawSpeedBase(float speed)
{
    m_oDynamics.SetYawSpeedBase(speed);
}

void ADynamicsSteer::SetRollSpeedBase(float speed)
{
    m_oDynamics.SetRollSpeedBase(speed);
}

void ADynamicsSteer::SetPositionOffset(const Toshi::TVector3& offset)
{
    m_oPositionOffset = offset;
}

void ADynamicsSteer::GetOrientation(Toshi::TQuaternion& orientation)
{
    orientation = m_oDynamics.m_oOrientation;
}

bool ADynamicsSteer::HasQuaternionOrientation()
{
    return true;
}

float ADynamicsSteer::GetSpeed()
{
    return 0.0f;
}

float ADynamicsSteer::GetSpeedRatio()
{
    return 0.0f;
}

float ADynamicsSteer::GetAngularVelocity()
{
    return 0.0f;
}

void ADynamicsSteer::GetFacingDir(Toshi::TVector3& direction)
{
    direction = Toshi::TVector3::VEC_POSX;
}

Toshi::TVector3 ADynamicsSteer::GetFacingDir()
{
    return Toshi::TVector3::VEC_POSX;
}

void ADynamicsSteer::SetFacingDir(Toshi::TVector3&)
{
}

void ADynamicsSteer::SetPosition(Toshi::TVector3& position)
{
    m_oDynamics.SetCurrentPosition(position);
}
