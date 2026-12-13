// ASteerKinematicsSimple2D: a point moving in the ground plane.
#include "ASteerKinematicsSimple2D.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASteerKinematicsSimple2D)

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
