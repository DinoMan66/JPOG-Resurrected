// ARoadNetwork: the road points on the terrain.
#include "ARoadNetwork.h"
#include "ARoadPoint.h"
#include "ARoadAddonType.h"
#include "ARoadSegment.h"
#include "ASimJPTerrain.h"
#include "ASaveData.h"
#include "AUnitFactoryUnitType.h"
#include "TTerrainInterface.h"
#include "TNewDelete.h"

int ARoadNetwork::GetRoadCount()
{
    int count = 0;
    for (unsigned int i = 0; i < m_uiGridSize * m_uiGridSize; i++)
    {
        count += m_pGrid[i].Count();
    }
    return count;
}

void ARoadNetwork::AddRoadSegment(ARoadPoint& start, ARoadPoint& end, bool update)
{
    ARoadSegment* segment = new ARoadSegment(&start, &end);
    if (start.AddSegment(segment, update))
    {
        end.AddSegment(segment, update);
    }
    else
    {
        delete segment;
    }
}

ARoadPoint* ARoadNetwork::GetRoadPoint(int x, int z) const
{
    unsigned int flags = m_pTerrain->GetUIFlags(x, z);
    if (flags == ASimJPTerrain::s_uiRoad || flags == ASimJPTerrain::s_uiBuilding || flags == ASimJPTerrain::s_uiFreeBuilding ||
        flags == ASimJPTerrain::s_uiFence || flags >= ASimJPTerrain::s_uiFreeBuildingHighRectBL)
    {
        Toshi::TNodeList<ARoadPoint>& points = GetGridSquare(x, z);
        for (Toshi::TNodeList<ARoadPoint>::Iterator it = points.Begin(); it != Toshi::TNodeList<ARoadPoint>::Iterator(points.End()); ++it)
        {
            const ARoadPoint::RoadPosition& position = it->GetPosition();
            if (position.m_sX == x && position.m_sY == z)
            {
                return it.Get();
            }
        }
    }
    return 0;
}

void ARoadNetwork::Draw()
{
    for (unsigned int i = 0; i < m_uiGridSize * m_uiGridSize; i++)
    {
        for (Toshi::TNodeList<ARoadPoint>::Iterator it = m_pGrid[i].Begin(); it != Toshi::TNodeList<ARoadPoint>::Iterator(m_pGrid[i].End()); ++it)
        {
            it->Draw();
        }
    }
}

void ARoadNetwork::PostDeserialise()
{
    for (unsigned int i = 0; i < m_uiGridSize * m_uiGridSize; i++)
    {
        for (Toshi::TNodeList<ARoadPoint>::Iterator it = m_pGrid[i].Begin(); it != Toshi::TNodeList<ARoadPoint>::Iterator(m_pGrid[i].End()); ++it)
        {
            it->UpdateAddonPosition();
        }
    }
    m_iCurrentSquare = 0;
    m_pCurrentPoint = 0;
    ProcessUnknowns(100);
}

void ARoadNetwork::SerialiseRoadPointPtr(ASaveData& data, const ARoadPoint* roadPoint)
{
    unsigned char x;
    unsigned char z;
    if (roadPoint == 0)
    {
        z = 255;
        x = 255;
    }
    else
    {
        x = static_cast<unsigned int>(roadPoint->GetPosition().m_sX) >> 3;
        z = static_cast<unsigned int>(roadPoint->GetPosition().m_sY) >> 3;
    }
    data.PutValue("RoadPointX", x);
    data.PutValue("RoadPointZ", z);
}

void ARoadNetwork::RemoveRoadPoint(ARoadPoint* roadPoint)
{
    m_iCurrentSquare = 0;
    m_pCurrentPoint = 0;
    GetGridSquare(roadPoint->GetPosition().m_sX, roadPoint->GetPosition().m_sY).Remove(roadPoint);
}

void ARoadNetwork::SafeDestroyRoads()
{
    m_iCurrentSquare = 0;
    m_pCurrentPoint = 0;
    for (unsigned int i = 0; i < m_uiGridSize * m_uiGridSize; i++)
    {
        bool removed;
        do
        {
            removed = false;
            Toshi::TNodeList<ARoadPoint>::Iterator it(m_pGrid[i].Begin());
            Toshi::TNodeList<ARoadPoint>::Iterator end(m_pGrid[i].End());
            while (it != end)
            {
                ARoadPoint* roadPoint = it.Get();
                ++it;
                if (roadPoint->RemoveSegments())
                {
                    removed = true;
                    break;
                }
            }
        }
        while (removed);
    }
}

bool __stdcall ARoadNetwork::AreUnderRoadLimit()
{
    return static_cast<int>(sm_pRoadUnitType->m_uiNumUnits) < sm_pRoadUnitType->m_iNumUnitsAllowed;
}
