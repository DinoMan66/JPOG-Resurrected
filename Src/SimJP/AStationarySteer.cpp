// AStationarySteer: every steering command is ignored; only position and facing are stored.
#include "AStationarySteer.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AStationarySteer)

AStationarySteer::AStationarySteer()
{
}

AStationarySteer::~AStationarySteer()
{
}

void AStationarySteer::Imp_StopSteeringEffect()
{
}

void AStationarySteer::Imp_StartSteeringEffect()
{
}

int AStationarySteer::Imp_GetMaxLOD() const
{
    return 0;
}

void AStationarySteer::Imp_ChangedLOD(int)
{
}

void AStationarySteer::Imp_Draw()
{
}

bool AStationarySteer::Imp_Command_FaceDirection(const Toshi::TVector3&)
{
    return false;
}

bool AStationarySteer::Imp_Command_SeekDrive(unsigned char)
{
    return false;
}

bool AStationarySteer::Imp_Command_SeekActionPoint(const AUnit&, const AActionPoint&, bool)
{
    return false;
}

bool AStationarySteer::Imp_Command_MaintainDistance(AUnit&, float)
{
    return false;
}

bool AStationarySteer::Imp_Command_SetAvoidUnit(AUnit&, float, bool)
{
    return false;
}

bool AStationarySteer::Imp_Command_SetTargetUnit(AUnit&, bool, bool, bool)
{
    return false;
}

bool AStationarySteer::Imp_Command_None()
{
    return false;
}

bool AStationarySteer::Imp_Command_StandStill()
{
    return false;
}

bool AStationarySteer::Imp_Command_SeekRandomly()
{
    return false;
}

bool AStationarySteer::Imp_Command_WanderLines()
{
    return false;
}

bool AStationarySteer::Imp_Command_WanderPathfindingSpecific()
{
    return false;
}

bool AStationarySteer::Imp_Command_SetTargetPoint(const Toshi::TVector3&, const Toshi::TVector3*)
{
    return false;
}

bool AStationarySteer::Imp_HasArrived() const
{
    return false;
}

bool AStationarySteer::Imp_Update(float)
{
    return false;
}

bool AStationarySteer::IsAvoidanceSteer()
{
    return false;
}

void AStationarySteer::SetDesiredSpeed(float)
{
}

float AStationarySteer::GetSpeedFromModifier(float)
{
    return 0.0f;
}

bool AStationarySteer::SetSeekOffset(float)
{
    return false;
}

float AStationarySteer::GetAngularVelocity()
{
    return 0.0f;
}

float AStationarySteer::GetSpeedRatio()
{
    return 0.0f;
}

void AStationarySteer::SetSpeed(float)
{
}

float AStationarySteer::GetSpeed()
{
    return 0.0f;
}

void AStationarySteer::GetMovementDir(Toshi::TVector3& direction)
{
    direction = Toshi::TVector3::VEC_ZERO;
}

void AStationarySteer::GetVelocity(Toshi::TVector3& velocity)
{
    velocity = Toshi::TVector3::VEC_ZERO;
}

void AStationarySteer::SetFacingDir(Toshi::TVector3& direction)
{
    m_oFacing = direction;
}

void AStationarySteer::SetPosition(Toshi::TVector3& position)
{
    m_oPosition = position;
}

void AStationarySteer::GetFacingDir(Toshi::TVector3& direction)
{
    direction = m_oFacing;
}

void AStationarySteer::GetPosition(Toshi::TVector3& position)
{
    position = m_oPosition;
}

Toshi::TVector3 AStationarySteer::GetMovementDir()
{
    return Toshi::TVector3::VEC_ZERO;
}

Toshi::TVector3 AStationarySteer::GetVelocity()
{
    return Toshi::TVector3::VEC_ZERO;
}

Toshi::TVector3 AStationarySteer::GetFacingDir()
{
    return m_oFacing;
}

Toshi::TVector3 AStationarySteer::GetPosition()
{
    return m_oPosition;
}

void AStationarySteer::Imp_SetFacing(const Toshi::TVector3& facing)
{
    m_oFacing = facing;
}

bool AStationarySteer::Imp_SetPosition(const Toshi::TVector3& position)
{
    m_oPosition = position;
    return true;
}

void AStationarySteer::Imp_ClearTarget()
{
}

float AStationarySteer::Imp_GetCollisionRadius()
{
    return GetTraits().m_unk04;
}

bool AStationarySteer::Imp_Create(ASteer& steer, int lod)
{
    steer.GetPosition(m_oPosition);
    steer.GetFacingDir(m_oFacing);
    return true;
}

bool AStationarySteer::Imp_Create(const ASteerTraits& traits, const Toshi::TVector3& position, int lod)
{
    m_oPosition = position;
    m_oFacing = Toshi::TVector3::VEC_POSX;
    return true;
}
