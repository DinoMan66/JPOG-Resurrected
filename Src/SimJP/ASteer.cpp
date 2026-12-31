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

Toshi::TEmitter<ASteer, ASteer::SteerEvent>& ASteer::GetSteerEvent()
{
    return m_oSteerEvent;
}

const ARoadPoint* ASteer::GetNextRoadPoint() const
{
    return Imp_GetNextRoadPoint();
}

void ASteer::RoadSegmentInvalidated(const ARoadSegment* roadSegment)
{
    Imp_RoadSegmentInvalidated(roadSegment);
}

void ASteer::SetLockToGround(bool lock)
{
    Imp_SetLockToGround(lock);
}

float ASteer::GetCollisionRadius()
{
    return Imp_GetCollisionRadius();
}

void ASteer::Draw()
{
    Imp_Draw();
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
    Toshi::TVector3 current = GetSteerKinematics()->GetPosition();
    position = current;
}

void ASteer::GetFacingDir(Toshi::TVector3& direction)
{
    Toshi::TVector3 facing = GetSteerKinematics()->GetFacingDir();
    direction = facing;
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
    return *m_pUnitProxy.Get()->m_pUnit->GetUnitSteerTraits();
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
    float speed = GetSteerKinematics()->m_pTraits->m_unk20 * modifier;
    return speed;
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
    // the interaction is fetched but not used
    if (DoesSupportSteerInteraction())
        GetCurrentSteerInteraction();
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

void ASteer::SerialiseKinematics(ASaveData& data)
{
    data.StartSubSection("SteerKinematics");
    GetSteerKinematics()->Serialise(data);
    data.EndSubSection("SteerKinematics");
}

void ASteer::SetOwner(AUnit& unit)
{
    m_pUnitProxy = unit.m_oProxy;
}

ASteerKinematics* ASteer::DeserialiseKinematics(ASaveData& data, const Toshi::TClass* kinematicsClass)
{
    data.StartSubSection("SteerKinematics");
    ASteerKinematics* kinematics = static_cast<ASteerKinematics*>(kinematicsClass->CreateObject());
    kinematics->Deserialise(data, GetTraits());
    data.EndSubSection("SteerKinematics");
    return kinematics;
}

Toshi::TVector2 ASteer::GetRelativeToVehicle2D(const Toshi::TVector2& offset)
{
    Toshi::TVector3 facing = GetFacingDir();
    Toshi::TVector2 forward(facing.x, facing.z);
    forward.Normalise();
    Toshi::TVector2 right = forward;
    right.SetPerpendicular();
    Toshi::TVector2 relative = offset;
    relative.y = Toshi::TVector2::DotProduct(forward, offset);
    relative.x = Toshi::TVector2::DotProduct(right, offset);
    return relative;
}

ASteer::ASteer(const ASteer& other)
    : Toshi::TObject(other), m_oSteerEvent(this), m_pUnitProxy(0), m_fSpeedModifier(other.m_fSpeedModifier)
{
}
