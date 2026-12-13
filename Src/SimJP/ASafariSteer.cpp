// ASafariSteer: state flags, simple accessors and the steering overrides of the safari jeep.
#include "ASafariSteer.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASafariSteer)

const float __stdcall ASafariSteer::ImpassableWaterDepth()
{
    return ms_fImpassableWaterDepth;
}

const float __stdcall ASafariSteer::ImpassableMountainHeight()
{
    return -ms_fImpassableMountainHeight;
}

const Toshi::TVector3& ASafariSteer::GetRestPoint()
{
    return m_oRestPoint;
}

void ASafariSteer::SetAvoidState(const int& state)
{
    m_iAvoidState = state;
}

void ASafariSteer::SetSteerState(const int& state)
{
    m_iSteerState = state;
}

Toshi::TVector3 ASafariSteer::CalculateVehicleMomentum(const float&)
{
    return Toshi::TVector3();
}

void ASafariSteer::DetermineGearSpeeds(const float&)
{
}

void ASafariSteer::UpdateRPM()
{
}

void ASafariSteer::ClipToTerrain(Toshi::TVector3&)
{
}

float ASafariSteer::MaxTurnRate()
{
    if (m_iSteerState != 6)
    {
        return m_pTraits->m_unk10;
    }
    return m_fMaxTurnRate;
}

void ASafariSteer::StopAndWait()
{
    m_iAvoidState = 0;
    m_fUnk54 = 0.0f;
}

const float& ASafariSteer::GetRPMs()
{
    return m_fRPMs;
}

const float& ASafariSteer::GetCurrentTraction()
{
    return m_fTraction;
}

bool ASafariSteer::IsAvoidState(const int& state)
{
    return m_iAvoidState == state;
}

bool ASafariSteer::IsSteerState(const int& state)
{
    return m_iSteerState == state;
}

void ASafariSteer::ResetFuel()
{
    m_fFuel = m_fMaxFuel;
    m_uiFlags &= ~0x200;
}

bool ASafariSteer::HasFuelLeft()
{
    if (m_fFuel <= 0.0f)
    {
        return false;
    }
    return true;
}

void ASafariSteer::WantsUserControl(bool wants)
{
    if (wants == true)
    {
        m_uiFlags |= 0x8;
    }
    else
    {
        m_uiFlags &= ~0x8;
    }
}

void ASafariSteer::SetFleeState()
{
    m_uiFlags |= 0x4;
}

bool ASafariSteer::IsFlagSet(JeepFlags flag)
{
    return (m_uiFlags & flag) != 0;
}

void ASafariSteer::RemoveFlag(JeepFlags flag)
{
    m_uiFlags &= ~flag;
}

void ASafariSteer::SetFlag(JeepFlags flag)
{
    m_uiFlags |= flag;
}

bool ASafariSteer::IsAtRestPoint()
{
    return IsSteerState(3);
}

void ASafariSteer::StopSteeringEffect()
{
    f643240();
}

bool ASafariSteer::IsRideComplete()
{
    return m_bRideComplete;
}

void ASafariSteer::SetUserControlled(bool controlled)
{
    if (controlled == true)
    {
        m_iPreviousSteerState = m_iSteerState;
        m_iSteerState = 6;
    }
    else
    {
        m_iSteerState = 3;
    }
}

float ASafariSteer::GetNormalisedRPMs()
{
    return m_fRPMs;
}

void ASafariSteer::SetRestPoint(Toshi::TVector3& position)
{
    m_oRestPoint = position;
    CreateGarageColliders();
}

void ASafariSteer::StopSteer()
{
    Imp_StopSteeringEffect();
}

void ASafariSteer::StartSteer()
{
    Imp_StartSteeringEffect();
    m_bRideComplete = false;
}

bool ASafariSteer::IsHeadingForEndPoint()
{
    return m_iSteerState == 2;
}

bool ASafariSteer::IsHeadingForStartPoint()
{
    return m_iSteerState == 1;
}

void ASafariSteer::ThrowEvent_JeepDestroyed()
{
    SteerEvent event;
    event.m_iType = 1;
    m_oSteerEvent.Throw(event);
}

ASteer::ASteerType ASafariSteer::GetVehicleType()
{
    return static_cast<ASteerType>(0);
}

void ASafariSteer::SetDesiredSpeed(float)
{
}

float ASafariSteer::GetSpeedFromModifier(float)
{
    return 0.0f;
}

bool ASafariSteer::SetSeekOffset(float)
{
    return false;
}

float ASafariSteer::GetAngularVelocity()
{
    return m_fAngularVelocity;
}

float ASafariSteer::GetSpeedRatio()
{
    return 0.0f;
}

bool ASafariSteer::SeekConstant()
{
    return false;
}

void ASafariSteer::SetSpeed(float)
{
}

float ASafariSteer::GetSpeed()
{
    return m_fSpeed;
}

void ASafariSteer::SetPosition(Toshi::TVector3& position)
{
    Imp_SetPosition(position);
}

void ASafariSteer::GetFacingDir(Toshi::TVector3& direction)
{
    direction = m_oFacing;
}

Toshi::TVector3 ASafariSteer::GetMovementDir()
{
    return Toshi::TVector3(0.0f, 0.0f, 0.0f);
}

Toshi::TVector3 ASafariSteer::GetDesiredPosition()
{
    return m_oDesiredPosition;
}

Toshi::TVector3 ASafariSteer::GetFacingDir()
{
    return m_oFacing;
}

const ASteerTraits& ASafariSteer::GetTraits()
{
    return *m_pTraits;
}

bool ASafariSteer::Command_SetUserControl(bool userControl)
{
    if (userControl)
    {
        m_uiFlags |= 0x20;
    }
    else
    {
        m_uiFlags &= ~0x20;
    }
    return true;
}

bool ASafariSteer::Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3* facing)
{
    return Imp_Command_SetTargetPoint(point, facing);
}

void ASafariSteer::SetDesiredPosition(Toshi::TVector3& position)
{
    m_oDesiredPosition = position;
    m_bAtDesiredPosition = false;
}

void ASafariSteer::SetFacingDir(Toshi::TVector3& direction)
{
    m_oFacing = direction;
}

void ASafariSteer::GetPosition(Toshi::TVector3& position)
{
    position = m_oPosition;
}

Toshi::TVector3 ASafariSteer::GetVelocity()
{
    return m_oFacing * m_fSpeed;
}

Toshi::TVector3 ASafariSteer::GetPosition()
{
    return m_oPosition;
}

void ASafariSteer::Imp_RoadPointInvalidated(const ARoadPoint*)
{
}

void ASafariSteer::Imp_RoadSegmentInvalidated(const ARoadSegment*)
{
}

bool ASafariSteer::Imp_IsOnRoadSegment(const ARoadSegment&) const
{
    return false;
}

void ASafariSteer::Imp_SetLockToGround(bool)
{
}

int ASafariSteer::Imp_GetMaxLOD() const
{
    return 0;
}

void ASafariSteer::Imp_ClearTarget()
{
}

void ASafariSteer::Imp_ChangedLOD(int)
{
}

bool ASafariSteer::Imp_Command_SetPushed(const Toshi::TVector3&, float)
{
    return true;
}

bool ASafariSteer::Imp_Command_FaceDirection(const Toshi::TVector3&)
{
    return false;
}

bool ASafariSteer::Imp_Command_SeekDrive(unsigned char)
{
    return false;
}

bool ASafariSteer::Imp_Command_SeekActionPoint(const AUnit&, const AActionPoint&, bool)
{
    return false;
}

bool ASafariSteer::Imp_Command_MaintainDistance(AUnit&, float)
{
    return false;
}

bool ASafariSteer::Imp_Command_SetTargetUnit(AUnit&, bool, bool, bool)
{
    return false;
}

bool ASafariSteer::Imp_Command_None()
{
    return false;
}

bool ASafariSteer::Imp_Command_SeekRandomly()
{
    return false;
}

bool ASafariSteer::Imp_Command_WanderLines()
{
    return false;
}

bool ASafariSteer::Imp_Command_WanderPathfindingSpecific()
{
    return false;
}

bool ASafariSteer::Imp_HasArrived() const
{
    return false;
}

void ASafariSteer::Imp_StopSteeringEffect()
{
    m_bSteeringEffect = false;
}

void ASafariSteer::Imp_StartSteeringEffect()
{
    m_bSteeringEffect = true;
}

bool ASafariSteer::Imp_IsInBuilding(const AUnit&) const
{
    return false;
}

void ASafariSteer::Imp_SetFacing(const Toshi::TVector3& facing)
{
    m_oFacing = facing;
}

bool ASafariSteer::Imp_Create(ASteer&, int)
{
    return true;
}

float ASafariSteer::Imp_GetCollisionRadius()
{
    return m_pTraits->m_unk04;
}

void ASafariSteer::Imp_Draw()
{
}

bool ASafariSteer::Imp_Command_SetAvoidUnit(AUnit&, float, bool)
{
    return true;
}

bool ASafariSteer::Imp_Command_StandStill()
{
    return true;
}

bool ASafariSteer::Imp_Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3*)
{
    m_oDesiredPosition = point;
    m_bAtDesiredPosition = false;
    return true;
}

void ASafariSteer::GetMovementDir(Toshi::TVector3& direction)
{
    direction = Toshi::TVector3(0.0f, 0.0f, 0.0f);
}

float ASafariSteer::GetNormalisedFuelLeft()
{
    float fuel = m_fFuel;
    if (fuel > 0.0f)
    {
        fuel /= m_fMaxFuel;
    }
    return fuel;
}
