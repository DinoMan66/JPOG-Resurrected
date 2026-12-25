// AHelicopterSteer: entering the flight states.
#include "AHelicopterSteer.h"
#include "TMath.h"

inline float AHelicopterSteer::GetFlyingHeight(const Toshi::TVector3& point) const
{
    return Toshi::TMath::Min(GetTerrainHeightAt(point) + m_fFlightHeight + m_cfFlightBandHeight / 2.0f, m_cfMaxFlightHeight);
}

void AHelicopterSteer::SetState_FlyToTarget_Strafe()
{
    m_oCurrWaypoint = m_oTargetPos;
    m_oCurrWaypoint.y = -GetFlyingHeight(m_oCurrWaypoint);
    m_bCurrWaypointDirValid = false;
    RemoveArrival();
    AttachArrival(m_oCurrWaypoint, GetTraits().m_fArrivalDistance);
    m_bHardCollisions = true;
    SetAvoidCollisions(true);
    m_fStrafeAngle = 0.0f;
    m_eState = static_cast<State>(0xB);
}

void AHelicopterSteer::SetState_FlyToOffsetTarget()
{
    m_oCurrWaypoint = m_oTargetPos;
    m_oCurrWaypoint.y = -GetFlyingHeight(m_oCurrWaypoint);
    m_bCurrWaypointDirValid = false;
    RemoveArrival();
    AttachArrival(m_oCurrWaypoint, GetTraits().m_fArrivalDistance);
    m_bHardCollisions = true;
    SetAvoidCollisions(true);
    m_eState = static_cast<State>(0xA);
}

void AHelicopterSteer::SetState_Takeoff()
{
    m_oCurrWaypoint = GetPosition();
    m_oCurrWaypoint.y = -GetFlyingHeight(m_oCurrWaypoint);
    m_bCurrWaypointDirValid = false;
    StopMovement();
    RemoveArrival();
    AttachArrival(m_oCurrWaypoint, m_fElevateArrivalUp);
    m_bHardCollisions = false;
    SetAvoidCollisions(false);
    m_eState = static_cast<State>(8);
}

void AHelicopterSteer::SetState_FlyToWaypoint()
{
    m_oCurrWaypoint = m_oTargetPos;
    m_oCurrWaypoint.y = -GetFlyingHeight(m_oCurrWaypoint);
    m_bCurrWaypointDirValid = false;
    RemoveArrival();
    AttachArrival(m_oCurrWaypoint, GetTraits().m_fArrivalDistance);
    m_bHardCollisions = true;
    SetAvoidCollisions(true);
    m_eState = static_cast<State>(9);
}

void AHelicopterSteer::SetState_Landing()
{
    StopMovement();
    m_oCurrWaypoint = m_oTargetPos;
    if (m_bTargetDirValid)
    {
        m_oCurrWaypointDir = m_oTargetDir;
        m_bCurrWaypointDirValid = true;
    }
    else
    {
        m_bCurrWaypointDirValid = false;
    }
    RemoveArrival();
    AttachArrival(m_oCurrWaypoint, m_fElevateArrivalDown);
    m_bHardCollisions = false;
    SetAvoidCollisions(false);
    m_eState = static_cast<State>(4);
}

void AHelicopterSteer::SetState_FlyToFlightHeight()
{
    m_oCurrWaypoint = m_oPosition;
    m_oCurrWaypoint.y = -GetFlyingHeight(m_oCurrWaypoint);
    m_bCurrWaypointDirValid = true;
    RemoveArrival();
    AttachArrival(m_oCurrWaypoint, m_fElevateArrivalUp);
    m_bHardCollisions = true;
    SetAvoidCollisions(true);
    m_eState = static_cast<State>(7);
}

void AHelicopterSteer::SetState_Landed()
{
    StopMovement();
    RemoveArrival();
    m_bHardCollisions = false;
    SetAvoidCollisions(false);
    m_bOnGround = true;
    m_eState = static_cast<State>(5);
}

void AHelicopterSteer::SetState_UserControl()
{
    RemoveArrival();
    DetachRotationArrival(0.5f);
    m_bHardCollisions = true;
    SetAvoidCollisions(true);
    m_eState = static_cast<State>(0);
}
