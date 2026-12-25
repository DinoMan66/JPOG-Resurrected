// AUnitRoadBuilding: a building that stands on a road.
#include "AUnitRoadBuilding.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "ARoadPoint.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitRoadBuilding)

AUnitRoadBuilding::AUnitRoadBuilding()
{
    m_pKinematicsObstructions = 0;
    m_unk11C = 0.0f;
    m_bUnk124 = true;
}

void AUnitRoadBuilding::DenitialiseUnitSpecific()
{
}

AKinematicsObstructionArray* AUnitRoadBuilding::GetKinematicsObstructionArray()
{
    return m_pKinematicsObstructions;
}

void AUnitRoadBuilding::PostBuildingClearRegion(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        ARoadPoint* roadPoint = m_pBuildingExits[i].GetRoadPoint();
        if (roadPoint)
        {
            terrain->SetUIFlags(roadPoint->m_oPosition.m_sX, roadPoint->m_oPosition.m_sY, ASimJPTerrain::s_uiRoad);
            roadPoint->SetAttachmentBuilding(false);
        }
    }
}
