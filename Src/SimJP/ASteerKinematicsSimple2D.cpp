// ASteerKinematicsSimple2D: a point moving in the ground plane.
#include "ASteerKinematicsSimple2D.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASteerKinematicsSimple2D)

const Toshi::TVector3& ASteerKinematicsSimple2D::GetPosition()
{
    return m_oPosition;
}

Toshi::TVector3 ASteerKinematicsSimple2D::GetVelocity()
{
    return Toshi::TVector3::VEC_ZERO;
}

float ASteerKinematicsSimple2D::GetSpeed()
{
    return m_fSpeed;
}

float ASteerKinematicsSimple2D::GetDesiredSpeed()
{
    return m_fSpeed;
}

float ASteerKinematicsSimple2D::GetAngularVelocity()
{
    return 0.0f;
}

const Toshi::TVector3& ASteerKinematicsSimple2D::GetSeekTarget()
{
    return m_oSeekTarget;
}

void ASteerKinematicsSimple2D::Halt()
{
}

bool ASteerKinematicsSimple2D::SeekFacing(const Toshi::TVector3& target, const Toshi::TVector3& facing, float distance, float angle)
{
    return Seek(target);
}

void ASteerKinematicsSimple2D::SetFacing(const Toshi::TVector3& facing)
{
}

void ASteerKinematicsSimple2D::SetSpeed(float speed)
{
    m_fSpeed = speed;
}

void ASteerKinematicsSimple2D::SetDesiredSpeed(float speed)
{
    m_fSpeed = speed;
}

void ASteerKinematicsSimple2D::SetDesiredMovementDir(const Toshi::TVector3& direction)
{
}

void ASteerKinematicsSimple2D::CancelSeekConstant()
{
    m_fSeekConstant = 0.0f;
}

bool ASteerKinematicsSimple2D::IsSeekingConstant()
{
    return m_fSeekConstant > 0.0f;
}

ASteerFacing* ASteerKinematicsSimple2D::GetFacing()
{
    return 0;
}

void ASteerKinematicsSimple2D::ProcessMovementToTarget(float deltaTime)
{
}

const Toshi::TVector3& ASteerKinematicsSimple2D::GetFacingDir()
{
    return Toshi::TVector3::VEC_POSX;
}

const Toshi::TVector3& ASteerKinematicsSimple2D::GetMovementDir()
{
    return Toshi::TVector3::VEC_POSX;
}

bool ASteerKinematicsSimple2D::Seek(const Toshi::TVector3& target)
{
    m_oSeekTarget = target;
    m_oPosition = target;
    return true;
}

void ASteerKinematicsSimple2D::ReconstructExactPosition(Toshi::TVector3& position)
{
    position = m_oPosition - m_oSeekTarget;
    position.Normalise();
    position.Multiply(m_fSeekConstant);
    position.Add(m_oSeekTarget);
}

bool ASteerKinematicsSimple2D::SetPosition(const Toshi::TVector3& position)
{
    m_oPosition = position;
    m_oSeekTarget = position;
    m_fSeekConstant = 0.0f;
    return true;
}

void ASteerKinematicsSimple2D::SetSeekConstant(const Toshi::TVector3& target)
{
    m_oSeekTarget = target;
    Toshi::TVector3 toTarget;
    toTarget = m_oSeekTarget - m_oPosition;
    m_fSeekConstant = toTarget.Magnitude();
}

bool ASteerKinematicsSimple2D::Create(const Toshi::TVector3& position, const Toshi::TVector3& direction, const ASteerTraits& traits, float speed)
{
    ASteerKinematics::Create(position, direction, traits, speed);
    m_fSeekConstant = 0.0f;
    m_fSpeed = speed;
    m_oPosition = position;
    m_oSeekTarget = position;
    return true;
}

// Continues where the old kinematics of the steering object, or the object itself, left off
bool ASteerKinematicsSimple2D::Create(ASteer& steer)
{
    ASteerKinematics::Create(steer);
    ASteerKinematics* kinematics = steer.GetSteerKinematics();
    if (kinematics)
    {
        if (kinematics->GetClass().IsExactly(GetClass()))
        {
            ASteerKinematicsSimple2D* other = static_cast<ASteerKinematicsSimple2D*>(kinematics);
            m_fSeekConstant = other->m_fSeekConstant;
            m_fSpeed = other->m_fSpeed;
            m_oPosition = other->m_oPosition;
            m_oSeekTarget = other->m_oSeekTarget;
        }
        else
        {
            m_fSpeed = kinematics->GetDesiredSpeed();
            m_oPosition = kinematics->GetPosition();
            if (kinematics->IsSeekingConstant())
            {
                m_oSeekTarget = kinematics->GetSeekTarget();
                Toshi::TVector3 toTarget = m_oSeekTarget - m_oPosition;
                m_fSeekConstant = toTarget.Magnitude();
            }
            else
            {
                m_oSeekTarget = m_oPosition;
                m_fSeekConstant = 0.0f;
            }
        }
    }
    else
    {
        m_fSeekConstant = 0.0f;
        m_fSpeed = steer.GetSpeed();
        m_oPosition = steer.GetPosition();
        m_oSeekTarget = m_oPosition;
    }
    return true;
}
