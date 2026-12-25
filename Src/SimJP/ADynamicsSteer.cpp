// ADynamicsSteer: steering driven by the physics simulation.
#include "ADynamicsSteer.h"
#include "TRandom.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;
// The smallest value and the range of the random speeds of a new steer (Imp_Create)
extern float g_841720;      // roll
extern float g_841724;      // yaw
extern float g_841728;      // bounce factor
extern float g_84172c;      // range of the roll
extern float g_841730;      // range of the yaw
extern float g_851160;      // range of the bounce factor

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADynamicsSteer)

ADynamicsSteer::~ADynamicsSteer()
{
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

void ADynamicsSteer::SetVelocity(const Toshi::TVector3& velocity)
{
    if (velocity.MagnitudeSq() > 0.01f)
    {
        m_oDynamics.StartTumbleEffect(velocity);
    }
}

Toshi::TVector3 ADynamicsSteer::GetPosition()
{
    Toshi::TVector3 position = m_oDynamics.m_oPosition;
    Toshi::TVector3 offset;
    Toshi::TQuaternion::RotateVector(offset, m_oDynamics.m_oOrientation, m_oPositionOffset);
    position.Subtract(offset);
    return position;
}

void ADynamicsSteer::GetPosition(Toshi::TVector3& position)
{
    position = m_oDynamics.m_oPosition;
    Toshi::TVector3 offset;
    Toshi::TQuaternion::RotateVector(offset, m_oDynamics.m_oOrientation, m_oPositionOffset);
    position.Subtract(offset);
}

bool ADynamicsSteer::Imp_Update(float deltaTime)
{
    if (m_bUnk84 && m_oDynamics.IsAtRest())
    {
        m_pUnitProxy->GetUnit()->SwitchToDefaultSteering();
        return true;
    }
    m_oDynamics.OnUpdate(deltaTime);
    return true;
}

bool ADynamicsSteer::Imp_Create(const ASteerTraits& traits, const Toshi::TVector3& position, int lod)
{
    m_oDynamics.SetCurrentPosition(position);
    m_oDynamics.UseIntegration_Euler();
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    m_oDynamics.SetRollSpeedToVelocityRatio(random.GetFloat() * g_84172c + g_841720);
    m_oDynamics.SetYawSpeedToVelocityRatio(random.GetFloat() * g_841730 + g_841724);
    m_oDynamics.SetBounceFactor(random.GetFloat() * g_851160 + g_841728);
    return true;
}

bool ADynamicsSteer::Imp_Create(ASteer& other, int lod)
{
    m_oDynamics.SetCurrentPosition(other.GetPosition());
    m_oDynamics.UseIntegration_Euler();
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    m_oDynamics.SetRollSpeedToVelocityRatio(random.GetFloat() * g_84172c + g_841720);
    m_oDynamics.SetYawSpeedToVelocityRatio(random.GetFloat() * g_841730 + g_841724);
    m_oDynamics.SetBounceFactor(random.GetFloat() * g_851160 + g_841728);
    return true;
}
