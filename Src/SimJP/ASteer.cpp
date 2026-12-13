// ASteer: command forwarders and the default implementations of the steering virtuals.
#include "ASteer.h"
#include "ASaveData.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASteer)

ASteer::ASteer() : m_oSteerEvent(this), m_pUnitProxy(0), m_fSpeedModifier(1.0f)
{
}

void ASteer::SetToCurrentFullSpeed()
{
    SetSpeed(GetSpeedFromModifier(m_fSpeedModifier));
}

void ASteer::SetToCurrentFullDesiredSpeed()
{
    SetDesiredSpeed(GetSpeedFromModifier(m_fSpeedModifier));
}

float ASteer::GetCurrentFullSpeed()
{
    return GetSpeedFromModifier(m_fSpeedModifier);
}

float ASteer::GetSpeedModifier() const
{
    return m_fSpeedModifier;
}

bool ASteer::SetSpeedModifier(float modifier)
{
    if (modifier < 0.0f)
    {
        return false;
    }
    m_fSpeedModifier = modifier;
    return true;
}

Toshi::TEmitter<ASteer, ASteer::SteerEvent>& ASteer::GetSteerEvent()
{
    return m_oSteerEvent;
}

AUnit& ASteer::GetParentUnit() const
{
    return *m_pUnitProxy->m_pUnit;
}

const ARoadPoint* ASteer::GetNextRoadPoint() const
{
    return Imp_GetNextRoadPoint();
}

const ARoadSegment* ASteer::GetCurrentRoadSegment() const
{
    return Imp_GetCurrentRoadSegment();
}

const ARoadPoint* ASteer::GetCurrentRoadPoint() const
{
    return Imp_GetCurrentRoadPoint();
}

void ASteer::RoadPointInvalidated(const ARoadPoint* roadPoint)
{
    Imp_RoadPointInvalidated(roadPoint);
}

void ASteer::RoadSegmentInvalidated(const ARoadSegment* roadSegment)
{
    Imp_RoadSegmentInvalidated(roadSegment);
}

bool ASteer::IsOnRoadSegment(const ARoadSegment& roadSegment) const
{
    return Imp_IsOnRoadSegment(roadSegment);
}

AUnitBuilding* ASteer::GetCurrentlyInsideBuilding() const
{
    return Imp_GetCurrentlyInsideBuilding();
}

bool ASteer::IsInBuilding(const AUnit& building) const
{
    return Imp_IsInBuilding(building);
}

void ASteer::SetLockToGround(bool lock)
{
    Imp_SetLockToGround(lock);
}

void ASteer::SetFacing(const Toshi::TVector3& facing)
{
    Imp_SetFacing(facing);
}

bool ASteer::SetPosition(const Toshi::TVector3& position)
{
    return Imp_SetPosition(position);
}

float ASteer::GetCollisionRadius()
{
    return Imp_GetCollisionRadius();
}

void ASteer::Draw()
{
    Imp_Draw();
}

bool ASteer::Command_SetTargetBuilding(AUnitBuilding& building, AInteriorNetworkNames::NetworkTypes type)
{
    return Imp_Command_SetTargetBuilding(building, type);
}

bool ASteer::Command_SetTargetRoadSegment(ARoadSegment& roadSegment)
{
    return Imp_Command_SetTargetRoadSegment(roadSegment);
}

bool ASteer::Command_DisconnectFromRoadNetwork()
{
    return Imp_Command_DisconnectFromRoadNetwork();
}

bool ASteer::Command_ConnectToRoadNetwork(ARoadPoint& roadPoint)
{
    return Imp_Command_ConnectToRoadNetwork(roadPoint);
}

bool ASteer::Command_SetPushed(const Toshi::TVector3& direction, float force)
{
    return Imp_Command_SetPushed(direction, force);
}

bool ASteer::Command_SeekDrive(unsigned char drive)
{
    return Imp_Command_SeekDrive(drive);
}

bool ASteer::Command_SeekActionPoint(const AUnit& unit, const AActionPoint& actionPoint, bool flag)
{
    return Imp_Command_SeekActionPoint(unit, actionPoint, flag);
}

bool ASteer::Command_MaintainDistance(AUnit& unit, float distance)
{
    return Imp_Command_MaintainDistance(unit, distance);
}

bool ASteer::Command_SetAvoidUnit(AUnit& unit, float distance, bool flag)
{
    return Imp_Command_SetAvoidUnit(unit, distance, flag);
}

bool ASteer::Command_SetTargetUnit(AUnit& unit, bool flag1, bool flag2, bool flag3)
{
    return Imp_Command_SetTargetUnit(unit, flag1, flag2, flag3);
}

bool ASteer::Command_None()
{
    return Imp_Command_None();
}

bool ASteer::Command_SeekRandomly()
{
    return Imp_Command_SeekRandomly();
}

bool ASteer::Command_WanderLines()
{
    return Imp_Command_WanderLines();
}

bool ASteer::Update(float deltaTime)
{
    return Imp_Update(deltaTime);
}

void ASteer::Command_Translate(const Toshi::TVector2&)
{
}

void ASteer::Command_Rotate(float)
{
}

void ASteer::Command_Elevate(float)
{
}

void ASteer::SetVehicleType(ASteerType)
{
}

ASteer::ASteerType ASteer::GetVehicleType()
{
    return static_cast<ASteerType>(0);
}

void ASteer::PostDeserialiseLink()
{
}

ASteerKinematics* ASteer::GetSteerKinematics()
{
    return 0;
}

unsigned char ASteer::GetObstructFlags()
{
    return 0;
}

bool ASteer::CancelSteerInteraction()
{
    return false;
}

bool ASteer::AssignSteerInteraction(ASteerInteraction*)
{
    return false;
}

ASteerInteraction* ASteer::GetCurrentSteerInteraction()
{
    return 0;
}

bool ASteer::DoesSupportSteerInteraction()
{
    return false;
}

bool ASteer::IsAvoidanceSteer()
{
    return true;
}

AUnit* ASteer::GetTargetedUnit() const
{
    return 0;
}

Toshi::TVector3 ASteer::GetPosition()
{
    return GetSteerKinematics()->GetPosition();
}

Toshi::TVector3 ASteer::GetFacingDir()
{
    return GetSteerKinematics()->GetFacingDir();
}

Toshi::TVector3 ASteer::GetVelocity()
{
    return GetSteerKinematics()->GetVelocity();
}

Toshi::TVector3 ASteer::GetMovementDir()
{
    return GetSteerKinematics()->GetMovementDir();
}

void ASteer::GetPosition(Toshi::TVector3& position)
{
    position = GetSteerKinematics()->GetPosition();
}

void ASteer::GetFacingDir(Toshi::TVector3& direction)
{
    direction = GetSteerKinematics()->GetFacingDir();
}

void ASteer::GetVelocity(Toshi::TVector3& velocity)
{
    velocity = GetSteerKinematics()->GetVelocity();
}

void ASteer::GetMovementDir(Toshi::TVector3& direction)
{
    direction = GetMovementDir();
}

const ARoadSegment* ASteer::Imp_GetCurrentRoadSegment() const
{
    return 0;
}

const ARoadPoint* ASteer::Imp_GetNextRoadPoint() const
{
    return 0;
}

const ARoadPoint* ASteer::Imp_GetCurrentRoadPoint() const
{
    return 0;
}

void ASteer::Imp_RoadPointInvalidated(const ARoadPoint*)
{
}

void ASteer::Imp_RoadSegmentInvalidated(const ARoadSegment*)
{
}

bool ASteer::Imp_IsOnRoadSegment(const ARoadSegment&) const
{
    return false;
}

AUnitBuilding* ASteer::Imp_GetCurrentlyInsideBuilding() const
{
    return 0;
}

bool ASteer::Imp_IsInBuilding(const AUnit&) const
{
    return false;
}

void ASteer::Imp_SetLockToGround(bool)
{
}

void ASteer::Imp_StopSteeringEffect()
{
}

void ASteer::Imp_StartSteeringEffect()
{
}

int ASteer::Imp_GetMaxLOD() const
{
    return 0;
}

void ASteer::Imp_SetFacing(const Toshi::TVector3&)
{
}

bool ASteer::Imp_Create(ASteer&, int)
{
    return false;
}

bool ASteer::Imp_Create(const ASteerTraits&, const Toshi::TVector3&, int)
{
    return false;
}

bool ASteer::Imp_SetPosition(const Toshi::TVector3&)
{
    return false;
}

void ASteer::Imp_ClearTarget()
{
}

float ASteer::Imp_GetCollisionRadius()
{
    return 0.0f;
}

void ASteer::Imp_ChangedLOD(int)
{
}

void ASteer::Imp_Draw()
{
}

bool ASteer::Imp_Command_SetTargetBuilding(AUnitBuilding&, AInteriorNetworkNames::NetworkTypes)
{
    return false;
}

bool ASteer::Imp_Command_SetTargetRoadSegment(ARoadSegment&)
{
    return false;
}

bool ASteer::Imp_Command_DisconnectFromRoadNetwork()
{
    return false;
}

bool ASteer::Imp_Command_ConnectToRoadNetwork(ARoadPoint&)
{
    return false;
}

bool ASteer::Imp_Command_SetPushed(const Toshi::TVector3&, float)
{
    return true;
}

bool ASteer::Imp_Command_FaceDirection(const Toshi::TVector3&)
{
    return false;
}

bool ASteer::Imp_Command_SeekDrive(unsigned char)
{
    return false;
}

bool ASteer::Imp_Command_SeekActionPoint(const AUnit&, const AActionPoint&, bool)
{
    return false;
}

bool ASteer::Imp_Command_MaintainDistance(AUnit&, float)
{
    return false;
}

bool ASteer::Imp_Command_SetAvoidUnit(AUnit&, float, bool)
{
    return false;
}

bool ASteer::Imp_Command_SetTargetUnit(AUnit&, bool, bool, bool)
{
    return false;
}

bool ASteer::Imp_Command_None()
{
    return false;
}

bool ASteer::Imp_Command_StandStill()
{
    return false;
}

bool ASteer::Imp_Command_SeekRandomly()
{
    return false;
}

bool ASteer::Imp_Command_WanderLines()
{
    return false;
}

bool ASteer::Imp_Command_WanderPathfindingSpecific()
{
    return false;
}

bool ASteer::Imp_Command_SetTargetPoint(const Toshi::TVector3&, const Toshi::TVector3*)
{
    return false;
}

bool ASteer::Imp_HasArrived() const
{
    return false;
}

float ASteer::GetSpeed()
{
    return GetSteerKinematics()->GetSpeed();
}

const ASteerTraits& ASteer::GetTraits()
{
    return *m_pUnitProxy->m_pUnit->GetUnitSteerTraits();
}

float ASteer::GetSpeedRatio()
{
    return GetSteerKinematics()->GetSpeedRatio();
}

float ASteer::GetAngularVelocity()
{
    return GetSteerKinematics()->GetAngularVelocity();
}

bool ASteer::SetSeekOffset(float offset)
{
    return GetSteerKinematics()->SetSeekOffset(offset);
}

float ASteer::GetSpeedFromModifier(float modifier)
{
    return GetSteerKinematics()->m_pTraits->m_unk20 * modifier;
}

bool ASteer::HasQuaternionOrientation()
{
    return false;
}

void ASteer::GetOrientation(Toshi::TQuaternion&)
{
}

void ASteer::SetSpeed(float speed)
{
    GetSteerKinematics()->SetSpeed(speed);
}

void ASteer::SetDesiredSpeed(float speed)
{
    GetSteerKinematics()->SetDesiredSpeed(speed);
}

void ASteer::SetPosition(Toshi::TVector3& position)
{
    GetSteerKinematics()->SetPosition(position);
}

void ASteer::SetFacingDir(Toshi::TVector3& direction)
{
    GetSteerKinematics()->SetFacing(direction);
}

void ASteer::SetVelocity(const Toshi::TVector3&)
{
}

void ASteer::SetPositionOffset(const Toshi::TVector3&)
{
}

void ASteer::ValidateLOD(int& lod)
{
    int maxLOD = Imp_GetMaxLOD();
    if (lod < 0)
    {
        lod = 0;
    }
    if (lod > maxLOD)
    {
        lod = maxLOD;
    }
}

void __stdcall ASteer::ToggleDebugFlag(unsigned int flag)
{
    if ((ms_uiDebugFlags & flag) != 0)
    {
        ms_uiDebugFlags &= ~flag;
    }
    else
    {
        ms_uiDebugFlags |= flag;
    }
}

void __stdcall ASteer::SetDebugFlag(unsigned int flag, bool enable)
{
    if (enable == true)
    {
        ms_uiDebugFlags |= flag;
    }
    else
    {
        ms_uiDebugFlags &= ~flag;
    }
}

bool ASteer::Serialise(ASaveData& data, AUnit& unit, int version)
{
    data.PutValue("SpeedModifier", m_fSpeedModifier);
    return true;
}
