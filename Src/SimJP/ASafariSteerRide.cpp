// ASafariSteer: the start of a ride.
#include "ASafariSteer.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "ASafariNetwork.h"
#include "ASafariPoint.h"

void ASafariSteer::PrepareRide()
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    m_bAtDesiredPosition = false;
    m_bRideComplete = false;
    m_bSteeringEffect = true;
    m_pPreviousPoint = 0;
    m_iPointIndex = 0;
    m_pCurrentPoint = m_pNetwork->GetSafariPoint(0);
    Toshi::TVector2 point = m_pCurrentPoint->GetPosition();
    Toshi::TVector3 position(point.x, 0.0f, point.y);
    terrain->GetLODHeightWithOffset(position);
    SetDesiredPosition(position);
    m_vSourceWaypoint.x = m_oRestPoint.x;
    m_vSourceWaypoint.y = m_oRestPoint.z;
    m_vDestWaypoint = point;
    m_fFuel = m_fMaxFuel;
    m_unkE9 = 0;
    m_unkE8 = 0;
    m_iAvoidState = 4;
    m_iSteerState = 5;
    m_uiFlags &= ~0x40;
}
