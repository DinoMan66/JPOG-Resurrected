// AHelicopterSteer: the kinds of targets.
#include "AHelicopterSteer.h"
#include "AUnitBuilding.h"

void AHelicopterSteer::InitTargetData(const Toshi::TVector3& point, float height)
{
    InitTargetData();
    m_eTargetType = 0;
    m_oTargetPos = point;
    m_fTargetDist = height;
    ClipCoordsToMap(m_oTargetPos.x, m_oTargetPos.z);
}

void AHelicopterSteer::InitTargetData(const AUnitBuilding& building)
{
    InitTargetData();
    m_iLandingHelipad = 0;
    m_eTargetType = 2;
    m_pTargetProxy = building.m_oProxy;
    m_bTargetDirValid = true;
    building.GetHelipadPosition(m_oTargetPos, m_oTargetDir, 0);
}

void AHelicopterSteer::InitTargetData(const AUnit& unit, float height)
{
    InitTargetData();
    m_pTargetProxy = unit.m_oProxy;
    m_eTargetType = 1;
    m_fTargetDist = height;
}
