// ALODRoadSteer: loading.
#include "ALODRoadSteer.h"
#include "AUnitStaff.h"
#include "AActiveUnit.h"
#include "ASimJPTerrain.h"
#include "ARoadPoint.h"
#include "ARoadPath.h"
#include "AUnitManager.h"
#include "ASaveData.h"
#include "AParkManager.h"
#include "ARoadNetwork.h"
#include "TNewDelete.h"
#include "AUnit.h"
#include "ARoadSegment.h"
#include "ASteerInteractions.h"

bool ALODRoadSteer::Deserialise(ASaveData& data, AUnit& unit, int lod)
{
    ARoadNetwork* roadNetwork = AParkManager::GetRoadNetwork();
    ASteer::Deserialise(data, unit, lod);
    m_pKinematics = DeserialiseKinematics(data, GetKinematicsClassForLod(lod));
    data.GetValue("Flags", m_ucFlags);
    if (m_ucFlags & 4)
    {
        ARoadPoint* roadPoint;
        roadNetwork->DeserialiseRoadPointPtr(data, roadPoint);
        m_pRoadPoint = roadPoint;
    }
    if (m_ucFlags & 8)
    {
        ARoadPoint* otherPoint;
        roadNetwork->DeserialiseRoadPointPtr(data, otherPoint);
        if (m_pRoadPoint)
        {
            m_pRoadSegment = m_pRoadPoint->GetSegmentForRoadPoint(otherPoint);
            if (m_pRoadSegment)
            {
                IncrementSegmentPopulation(m_pRoadSegment);
            }
        }
        else
        {
            m_pRoadSegment = 0;
        }
    }
    if (m_ucFlags & 0x10)
    {
        m_pRoadPath = new ARoadPath;
        data.GetObject(*m_pRoadPath);
    }
    if (m_ucFlags & 0x20)
    {
        AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, m_oTargetUnit);
    }
    if ((m_ucFlags & 0x40) && m_pRoadSegment && m_pRoadPoint)
    {
        SeekRoadPoint(*m_pRoadSegment->GetOtherEnd(m_pRoadPoint));
    }
    return true;
}