// ASteerKinematics: the default movement model of a steer; it does not move anything itself.
#include "ASteer.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASteerKinematics)

bool ASteerKinematics::Serialise(ASaveData& data)
{
    return true;
}

bool ASteerKinematics::Deserialise(ASaveData& data, const ASteerTraits& traits)
{
    m_pTraits = const_cast<ASteerTraits*>(&traits);
    return true;
}

bool ASteerKinematics::Create(ASteer& steer)
{
    m_pTraits = const_cast<ASteerTraits*>(&steer.GetTraits());
    return true;
}

bool ASteerKinematics::Create(const Toshi::TVector3& position, const Toshi::TVector3& facing,
                              const ASteerTraits& traits, float speed)
{
    m_pTraits = const_cast<ASteerTraits*>(&traits);
    return true;
}

float ASteerKinematics::GetSpeed()
{
    return 0.0f;
}

float ASteerKinematics::GetDesiredSpeed()
{
    return 0.0f;
}

float ASteerKinematics::GetAngularVelocity()
{
    return 0.0f;
}

const Toshi::TVector3& ASteerKinematics::GetSeekTarget()
{
    return GetPosition();
}

bool ASteerKinematics::IsFacingAtDesiredFacing()
{
    return true;
}

void ASteerKinematics::ReconstructExactPosition(Toshi::TVector3& position)
{
    position = GetPosition();
}

void ASteerKinematics::ReconstructExactFacing(Toshi::TVector3& facing)
{
    facing = GetFacingDir();
}

void ASteerKinematics::Halt()
{
}

void ASteerKinematics::Update(float deltaTime, AKinematicsObstructionArray* obstructions)
{
}

bool ASteerKinematics::Seek(const Toshi::TVector3& target)
{
    return true;
}

bool ASteerKinematics::SeekFacing(const Toshi::TVector3& target, const Toshi::TVector3& facing, float a, float b)
{
    return true;
}

bool ASteerKinematics::SetPosition(const Toshi::TVector3& position)
{
    return false;
}

void ASteerKinematics::SetFacing(const Toshi::TVector3& facing)
{
}

void ASteerKinematics::SetSpeed(float speed)
{
}

void ASteerKinematics::SetDesiredSpeed(float speed)
{
}

void ASteerKinematics::SetDesiredMovementDir(const Toshi::TVector3& direction)
{
}

void ASteerKinematics::SetLockToGround(bool lock)
{
}

void ASteerKinematics::SetPinnedPosition(bool pinned)
{
}

void ASteerKinematics::SetMaxTurnRate(float rate)
{
}

float ASteerKinematics::GetMaxTurnRate()
{
    return m_pTraits->m_unk10;
}

bool ASteerKinematics::SetSeekOffset(float offset)
{
    return false;
}

void ASteerKinematics::SetSeekConstant(const Toshi::TVector3& target)
{
}

void ASteerKinematics::CancelSeekConstant()
{
}

bool ASteerKinematics::IsSeekingConstant()
{
    return false;
}

void ASteerKinematics::SetFullSpeed()
{
    SetDesiredSpeed(m_pTraits->m_unk20);
}

float ASteerKinematics::GetSpeedFromModifier(float modifier)
{
    return modifier * m_pTraits->m_unk20;
}

const ASteerTraits& ASteerKinematics::GetTraits()
{
    return *m_pTraits;
}

const Toshi::TVector3& ASteerKinematics::GetFacingDir()
{
    return Toshi::TVector3::VEC_POSX;
}

const Toshi::TVector3& ASteerKinematics::GetMovementDir()
{
    return Toshi::TVector3::VEC_POSX;
}

const Toshi::TVector3& ASteerKinematics::GetPosition()
{
    return Toshi::TVector3::VEC_ZERO;
}

Toshi::TVector3 ASteerKinematics::GetVelocity()
{
    return Toshi::TVector3::VEC_ZERO;
}

ASteerKinematics::~ASteerKinematics()
{
}
