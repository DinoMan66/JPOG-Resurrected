// AHelicopterSteer: saving and loading.
#include "AHelicopterSteer.h"
#include "ASaveData.h"
#include "AUnitManager.h"

bool AHelicopterSteer::Serialise(ASaveData& data, AUnit& unit, int version)
{
    AAirSteer::Serialise(data, unit, version);
    data.StartSubSection("AHelicopterSteer");
    data.PutValue("CommandMode", static_cast<int>(m_eCommandMode));
    data.PutValue("State", static_cast<int>(m_eState));
    data.PutValue("Orientation", m_oOrientation);
    data.PutValue("Arrived", m_bArrived);
    data.PutValue("FlightHeight", m_fFlightHeight);
    data.PutValue("TargetMode", static_cast<int>(m_eTargetType));
    data.PutValue("CurrWaypoint", m_oCurrWaypoint);
    data.PutValue("CurrWaypointDir", m_oCurrWaypointDir);
    data.PutValue("CurrWaypointDirValid", m_bCurrWaypointDirValid);
    data.PutValue("TargetPos", m_oTargetPos);
    data.PutValue("TargetDir", m_oTargetDir);
    data.PutValue("TargetDirValid", m_bTargetDirValid);
    AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, m_pTargetProxy);
    data.PutValue("TargetAngleValid", m_bTargetAngleValid);
    data.PutValue("TargetAngle", m_fTargetAngle);
    data.PutValue("TargetDist", m_fTargetDist);
    data.PutValue("StrafeAngle", m_fStrafeAngle);
    data.PutValue("TargetMaxStrafeDist", m_fTargetMaxStrafeDist);
    data.PutValue("TargetMinStrafeDist", m_fTargetMinStrafeDist);
    data.PutValue("ElevateControl", m_fElevateControl);
    data.PutValue("RotateControl", m_fRotateControl);
    data.PutValue("TranslateControl", m_oTranslateControl);
    data.PutValue("AestheticYaw", m_fAestheticYaw);
    data.PutValue("AestheticPitch", m_fRollAesthetic);
    data.PutValue("AestheticRoll", m_fPitchAesthetic);
    data.PutValue("AestheticRotorSpeed", m_fAestheticRotorSpeed);
    data.PutValue("CopterOnGround", m_bOnGround);
    data.PutValue("SwayModifier", m_fSwayModifier);
    data.PutValue("AvoidCollisions", m_bAvoidCollisions);
    data.PutValue("TimeSinceLastCollision", m_fTimeSinceLastCollision);
    data.PutValue("LastCollisionSteerControl", m_oLastCollisionSteerControl);
    data.PutValue("LandingHelipad", m_iLandingHelipad);
    data.PutValue("CheckLandingPad", m_bTakingOff);
    data.PutValue("LastLandingPad", m_oLastLandingPad);
    data.EndSubSection("AHelicopterSteer");
    return true;
}

bool AHelicopterSteer::Deserialise(ASaveData& data, AUnit& unit, int version)
{
    int value;
    AAirSteer::Deserialise(data, unit, version);
    data.StartSubSection("AHelicopterSteer");
    data.GetValue("CommandMode", value);
    m_eCommandMode = static_cast<CommandMode>(value);
    data.GetValue("State", value);
    m_eState = static_cast<State>(value);
    data.GetValue("Orientation", m_oOrientation);
    data.GetValue("Arrived", m_bArrived);
    data.GetValue("FlightHeight", m_fFlightHeight);
    data.GetValue("TargetMode", value);
    m_eTargetType = static_cast<int>(value);
    data.GetValue("CurrWaypoint", m_oCurrWaypoint);
    data.GetValue("CurrWaypointDir", m_oCurrWaypointDir);
    data.GetValue("CurrWaypointDirValid", m_bCurrWaypointDirValid);
    data.GetValue("TargetPos", m_oTargetPos);
    data.GetValue("TargetDir", m_oTargetDir);
    data.GetValue("TargetDirValid", m_bTargetDirValid);
    AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, m_pTargetProxy);
    data.GetValue("TargetAngleValid", m_bTargetAngleValid);
    data.GetValue("TargetAngle", m_fTargetAngle);
    data.GetValue("TargetDist", m_fTargetDist);
    data.GetValue("StrafeAngle", m_fStrafeAngle);
    data.GetValue("TargetMaxStrafeDist", m_fTargetMaxStrafeDist);
    data.GetValue("TargetMinStrafeDist", m_fTargetMinStrafeDist);
    data.GetValue("ElevateControl", m_fElevateControl);
    data.GetValue("RotateControl", m_fRotateControl);
    data.GetValue("TranslateControl", m_oTranslateControl);
    data.GetValue("AestheticYaw", m_fAestheticYaw);
    data.GetValue("AestheticPitch", m_fRollAesthetic);
    data.GetValue("AestheticRoll", m_fPitchAesthetic);
    data.GetValue("AestheticRotorSpeed", m_fAestheticRotorSpeed);
    data.GetValue("CopterOnGround", m_bOnGround);
    data.GetValue("SwayModifier", m_fSwayModifier);
    data.GetValue("AvoidCollisions", m_bAvoidCollisions);
    data.GetValue("TimeSinceLastCollision", m_fTimeSinceLastCollision);
    data.GetValue("LastCollisionSteerControl", m_oLastCollisionSteerControl);
    if (data.GetClassVersionMajor(m_sClass) < 2)
    {
        m_iLandingHelipad = -1;
    }
    else
    {
        data.GetValue("LandingHelipad", m_iLandingHelipad);
    }
    if (data.GetClassVersionMajor(m_sClass) < 3)
    {
        m_bTakingOff = false;
        m_oLastLandingPad = Toshi::TVector3::VEC_ZERO;
    }
    else
    {
        data.GetValue("CheckLandingPad", m_bTakingOff);
        data.GetValue("LastLandingPad", m_oLastLandingPad);
    }
    data.EndSubSection("AHelicopterSteer");
    return true;
}
