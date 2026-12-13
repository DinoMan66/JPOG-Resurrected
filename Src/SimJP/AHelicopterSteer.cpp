// AHelicopterSteer: steering and flight states of a helicopter.
#include "AHelicopterSteer.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AHelicopterSteer)

const AHelicopterSteer::State& AHelicopterSteer::GetSteerState()
{
    return m_eState;
}

bool AHelicopterSteer::IsAvoidanceSteer()
{
    return false;
}

float AHelicopterSteer::GetSwayModifier() const
{
    return m_fSwayModifier;
}

AUnit* AHelicopterSteer::GetTargetedUnit() const
{
    return TargettedUnit();
}

void AHelicopterSteer::Command_RotateWorld(float amount)
{
    Command_Rotate(amount);
}

void AHelicopterSteer::Command_ElevateWorld(float amount)
{
    Command_Elevate(amount);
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
    f631170();
    f633860(1);
}

void AHelicopterSteer::Command_Land(const AUnitBuilding& building)
{
    f631290(building);
    f633860(4);
}

void AHelicopterSteer::Command_FlyTo(AUnit& unit, float height)
{
    f6338a0(unit, height);
    f633860(2);
}

void AHelicopterSteer::Command_FlyTo(const Toshi::TVector3& point, float height)
{
    f631230(point, height);
    f633860(2);
}

void AHelicopterSteer::Command_SetUserControl()
{
    f631170();
    f633860(0);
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
    if (GetDistToWaypoint2d() < 0.1f)
    {
        return true;
    }
    return false;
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
    f6338a0(unit, 0.0f);
    f633860(2);
    return true;
}

bool AHelicopterSteer::Imp_Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3* facing)
{
    f631230(point, 0.0f);
    f633860(2);
    return true;
}

void AHelicopterSteer::Command_Land(const Toshi::TVector3& point)
{
    f631230(point, 0.0f);
    f633860(4);
}

void AHelicopterSteer::SetPosition(Toshi::TVector3& position)
{
    m_oPosition = position;
    ClipCoordsToMap(m_oPosition.x, m_oPosition.z);
}
