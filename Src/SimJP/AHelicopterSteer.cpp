// AHelicopterSteer: steering and flight states of a helicopter.
#include "AHelicopterSteer.h"
#include "AUnit.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AHelicopterSteer)


bool AHelicopterSteer::IsAvoidanceSteer()
{
    return false;
}


AUnit* AHelicopterSteer::GetTargetedUnit() const
{
    return TargettedUnit();
}



bool AHelicopterSteer::IsTakingOff() const
{
    if (m_bTakingOff && (m_eState == 7 || m_eState == 8))
    {
        return true;
    }
    return false;
}

bool AHelicopterSteer::IsLanding() const
{
    return m_eState == 4;
}

bool AHelicopterSteer::IsFlying() const
{
    return !m_bOnGround;
}

void AHelicopterSteer::Command_Hover()
{
    InitTargetData();
    SetCommandMode(static_cast<CommandMode>(1));
}

void AHelicopterSteer::Command_Land(const AUnitBuilding& building)
{
    InitTargetData(building);
    SetCommandMode(static_cast<CommandMode>(4));
}

void AHelicopterSteer::Command_FlyTo(AUnit& unit, float height)
{
    InitTargetData(unit, height);
    SetCommandMode(static_cast<CommandMode>(2));
}

void AHelicopterSteer::Command_FlyTo(const Toshi::TVector3& point, float height)
{
    InitTargetData(point, height);
    SetCommandMode(static_cast<CommandMode>(2));
}

void AHelicopterSteer::Command_SetUserControl()
{
    InitTargetData();
    SetCommandMode(static_cast<CommandMode>(0));
}

void AHelicopterSteer::ResetOrientationAesthetics()
{
    m_fPitchAesthetic = 0.0f;
    m_fRollAesthetic = 0.0f;
}

AUnit* AHelicopterSteer::TargettedUnit() const
{
    if (m_eTargetType == 1)
    {
        return m_pTargetProxy->m_pUnit;
    }
    return 0;
}

float AHelicopterSteer::GetRadius() const
{
    return 7.0f;
}

float AHelicopterSteer::GetMaxHeight() const
{
    return -5.0f;
}

float AHelicopterSteer::GetMinHeight() const
{
    return 0.0f;
}

void AHelicopterSteer::SetAvoidCollisions(bool avoid)
{
    m_bAvoidCollisions = avoid;
}

void AHelicopterSteer::SetState_PreTakeoff()
{
    m_eState = static_cast<State>(6);
}

bool AHelicopterSteer::OverWaypoint() const
{
    return GetDistToWaypoint2d() < 0.1f;
}

float AHelicopterSteer::GetHeightFromCoord(const Toshi::TVector3& point) const
{
    return -(GetTerrainHeightAt(point) + point.y);
}

bool AHelicopterSteer::Imp_HasArrived() const
{
    return m_bArrived;
}

bool AHelicopterSteer::Imp_Command_SetTargetUnit(AUnit& unit, bool flag1, bool flag2, bool flag3)
{
    InitTargetData(unit, 0.0f);
    SetCommandMode(static_cast<CommandMode>(2));
    return true;
}

bool AHelicopterSteer::Imp_Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3* facing)
{
    InitTargetData(point, 0.0f);
    SetCommandMode(static_cast<CommandMode>(2));
    return true;
}

void AHelicopterSteer::Command_Land(const Toshi::TVector3& point)
{
    InitTargetData(point, 0.0f);
    SetCommandMode(static_cast<CommandMode>(4));
}

void AHelicopterSteer::SetPosition(Toshi::TVector3& position)
{
    m_oPosition = position;
    ClipCoordsToMap(m_oPosition.x, m_oPosition.z);
}

bool AHelicopterSteer::Imp_Create(const ASteerTraits& traits, const Toshi::TVector3& position, int lod)
{
    AAirSteer::Imp_Create(traits, position, lod);
    return true;
}

void AHelicopterSteer::SetCommandMode(CommandMode mode)
{
    m_bArrived = false;
    m_eCommandMode = mode;
    m_eState = static_cast<State>(1);
    UpdateWaypoint(true, 0.0f);
    SetNextState();
}

void AHelicopterSteer::GetAestheticData(float& a, float& b, float& c, float& d) const
{
    b = m_fRollAesthetic;
    c = m_fPitchAesthetic;
    a = m_fAestheticYaw;
    d = m_fAestheticRotorSpeed;
}

void AHelicopterSteer::Command_FlyTo(AUnit& unit, float height, float speed)
{
    InitTargetData(unit, height);
    m_bTargetAngleValid = true;
    m_fTargetAngle = speed;
    SetCommandMode(static_cast<CommandMode>(2));
}

void AHelicopterSteer::Command_FlyTo(const Toshi::TVector3& point, float height, float speed)
{
    InitTargetData(point, height);
    m_bTargetAngleValid = true;
    m_fTargetAngle = speed;
    SetCommandMode(static_cast<CommandMode>(2));
}

// Where the target will be after some time
void AHelicopterSteer::PredictTargetPosition(Toshi::TVector3& position, float time) const
{
    if (m_eTargetType == 1)
    {
        AUnit* unit = m_pTargetProxy->m_pUnit;
        if (unit)
        {
            position = unit->GetSteer().GetPosition() + unit->GetSteer().GetVelocity() * time;
            return;
        }
        position = m_oTargetPos;
    }
    else
    {
        position = m_oTargetPos;
    }
}

float AHelicopterSteer::GetDistToWaypoint2d() const
{
    return Toshi::TVector2(m_oCurrWaypoint.x - m_oPosition.x, m_oCurrWaypoint.z - m_oPosition.z).Magnitude();
}
