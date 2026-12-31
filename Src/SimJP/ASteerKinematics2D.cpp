// ASteerKinematics2D: ground movement with a facing.
#include "ASteerKinematics2D.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASteerKinematics2D)

const Toshi::TVector3& ASteerKinematics2D::GetPosition()
{
    return m_oPosition;
}

const Toshi::TVector3& ASteerKinematics2D::GetFacingDir()
{
    return m_oFacing;
}

const Toshi::TVector3& ASteerKinematics2D::GetMovementDir()
{
    return m_oFacing;
}

float ASteerKinematics2D::GetDesiredSpeed()
{
    return m_fDesiredSpeed;
}

float ASteerKinematics2D::GetAngularVelocity()
{
    return 0.0f;
}

const Toshi::TVector3& ASteerKinematics2D::GetSeekTarget()
{
    return m_oSeekTarget;
}

void ASteerKinematics2D::Halt()
{
    m_fSpeed = 0.0f;
}

void ASteerKinematics2D::SetSpeed(float speed)
{
    m_fSpeed = speed;
    m_fDesiredSpeed = speed;
}

void ASteerKinematics2D::SetDesiredSpeed(float speed)
{
    m_fDesiredSpeed = speed;
}

bool ASteerKinematics2D::SetSeekOffset(float offset)
{
    m_fSeekOffset = offset;
    return true;
}

void ASteerKinematics2D::CancelSeekConstant()
{
    m_ucFlags &= ~4;
}

bool ASteerKinematics2D::IsSeekingConstant()
{
    return (m_ucFlags & 4) != 0;
}

void ASteerKinematics2D::SetPinnedPosition(bool pinned)
{
    if (pinned)
    {
        m_ucFlags |= 2;
    }
    else
    {
        m_ucFlags &= ~2;
    }
}

void ASteerKinematics2D::SetLockToGround(bool lock)
{
    if (lock)
    {
        m_ucFlags |= 1;
    }
    else
    {
        m_ucFlags &= ~1;
    }
}

void ASteerKinematics2D::SetDesiredMovementDir(const Toshi::TVector3& direction)
{
    m_oDesiredMovementDir = direction;
}

bool ASteerKinematics2D::SetPosition(const Toshi::TVector3& position)
{
    m_oPosition = position;
    return true;
}

Toshi::TVector3 ASteerKinematics2D::GetVelocity()
{
    Toshi::TVector3 velocity = m_oFacing;
    velocity.Multiply(m_fSpeed);
    return velocity;
}

void ASteerKinematics2D::SetFacing(const Toshi::TVector3& facing)
{
    m_oFacing = facing;
    m_oDesiredMovementDir = facing;
}

float ASteerKinematics2D::GetSpeed()
{
    return m_fSpeed;
}

ASteerKinematics2D::~ASteerKinematics2D()
{
}

bool ASteerKinematics2D::Create(const Toshi::TVector3& position, const Toshi::TVector3& direction, const ASteerTraits& traits, float speed)
{
    ASteerKinematics::Create(position, direction, traits, speed);
    m_oFacing = direction;
    m_oDesiredMovementDir = direction;
    m_oPosition = position;
    m_fSpeed = speed;
    m_fDesiredSpeed = speed;
    m_fRemainingDelta = 0.0f;
    m_ucFlags = 1;
    m_fSeekOffset = 0.0f;
    m_oSeekTarget = position;
    return true;
}

// Continues where the old kinematics of the steering object, or the object itself, left off
bool ASteerKinematics2D::Create(ASteer& steer)
{
    ASteerKinematics::Create(steer);
    ASteerKinematics* kinematics = steer.GetSteerKinematics();
    if (kinematics)
    {
        if (kinematics->GetClass().IsExactly(GetClass()))
        {
            ASteerKinematics2D* other = static_cast<ASteerKinematics2D*>(kinematics);
            m_oFacing = other->m_oFacing;
            m_oDesiredMovementDir = other->m_oDesiredMovementDir;
            m_oPosition = other->m_oPosition;
            m_fSpeed = other->m_fSpeed;
            m_fDesiredSpeed = other->m_fDesiredSpeed;
            m_fRemainingDelta = other->m_fRemainingDelta;
            m_ucFlags = other->m_ucFlags;
            m_fSeekOffset = other->m_fSeekOffset;
            m_oSeekTarget = other->m_oSeekTarget;
        }
        else
        {
            kinematics->ReconstructExactFacing(m_oFacing);
            m_oDesiredMovementDir = m_oFacing;
            kinematics->ReconstructExactPosition(m_oPosition);
            m_fSpeed = kinematics->GetSpeed();
            m_fDesiredSpeed = kinematics->GetDesiredSpeed();
            m_fRemainingDelta = 0.0f;
            m_fSeekOffset = 0.0f;
            m_oSeekTarget = kinematics->GetSeekTarget();
            m_ucFlags = 1;
            if (kinematics->IsSeekingConstant())
            {
                m_ucFlags |= 4;
            }
        }
    }
    else
    {
        m_oFacing = steer.GetFacingDir();
        m_oDesiredMovementDir = steer.GetFacingDir();
        m_oPosition = steer.GetPosition();
        m_fSpeed = steer.GetSpeed();
        m_fDesiredSpeed = steer.GetSpeed();
        m_fRemainingDelta = 0.0f;
        m_ucFlags = 1;
        m_fSeekOffset = 0.0f;
        m_oSeekTarget = m_oPosition;
    }
    return true;
}
