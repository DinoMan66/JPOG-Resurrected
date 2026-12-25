// AHelicopterSteer: the target of the flight.
#include "AHelicopterSteer.h"

void AHelicopterSteer::InitTargetData()
{
    m_eTargetType = 0;
    m_oTargetPos = Toshi::TVector3::VEC_ZERO;
    m_oCurrWaypoint = Toshi::TVector3::VEC_ZERO;
    m_bCurrWaypointDirValid = false;
    m_oTargetDir = Toshi::TVector3::VEC_ZERO;
    m_bTargetDirValid = false;
    m_iLandingHelipad = -1;
    m_fTargetAngle = 0.0f;
    m_fTargetDist = 0.0f;
    m_bTargetAngleValid = false;
    ClipCoordsToMap(m_oTargetPos.x, m_oTargetPos.z);
    ClipCoordsToMap(m_oCurrWaypoint.x, m_oCurrWaypoint.z);
}
