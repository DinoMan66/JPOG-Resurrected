// ARoadPoint: its destruction.
#include "ARoadPoint.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AParkManager.h"
#include "ARoadNetwork.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "ASteer.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "TNewDelete.h"
#include "TTerrainInterface.h"

extern AApplication g_oTheApp;

ARoadPoint::~ARoadPoint()
{
    ARoadNetwork::GetUnitTypeForRoad()->DecrUnitCount();
    if (!g_oTheApp.GetRootTask()->GetGameController()->IsDying() && AUnitManager::GetUnitManager() != 0 &&
        !AUnitManager::GetUnitManager()->IsDying())
    {
        // No unit may still go to this point
        Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
        for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
        {
            if (!(it->GetUnitFlags() & AUnit::UNITFLAG_DYING))
            {
                it->GetSteer().RoadPointInvalidated(this);
            }
        }
    }

    // The block of the terrain mesh is not drawn as a road any more, see BuildDecals
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    int blockX = m_oPosition.m_sX >> ASimJPTerrain::s_uiTerrainUIShift;
    int blockZ = m_oPosition.m_sY >> ASimJPTerrain::s_uiTerrainUIShift;
    Toshi::TTerrainDecalMesh& mesh = terrain->GetSection(static_cast<unsigned int>(blockX) >> 1, static_cast<unsigned int>(blockZ) >> 1)->GetDecalMesh();
    unsigned char blockMask = mesh.GetBlockMask();
    unsigned int exitMask = mesh.GetExitMask();
    int block;
    unsigned char shift;
    if (blockX & 1)
    {
        if (blockZ & 1)
        {
            block = 8;
            shift = 12;
        }
        else
        {
            block = 2;
            shift = 4;
        }
    }
    else
    {
        if (blockZ & 1)
        {
            block = 4;
            shift = 8;
        }
        else
        {
            block = 1;
            shift = 0;
        }
    }
    blockMask &= ~block;
    blockMask &= ~(block << 4);
    exitMask &= ~(0xF << shift);
    mesh.SetMasks(exitMask, blockMask);

    if (m_unk28)
    {
        Toshi::TVector2 position(m_oPosition.m_sX, m_oPosition.m_sY);
        m_unk28->RemoveTrisWithMatchingPos2(position);
        if (m_unk28->GetNumPolys() == 0)
        {
            terrain->DestroyDecal(m_unk28);
        }
        m_unk28 = 0;
    }
    if (m_pSelectionDecal)
    {
        terrain->DestroyDecal(m_pSelectionDecal);
        m_pSelectionDecal = 0;
    }
    terrain->SetUIFlags(m_oPosition.m_sX, m_oPosition.m_sY, 0);
    delete m_pIntersection;
    m_pIntersection = 0;
    AParkManager::GetRoadNetwork()->RemoveRoadPoint(this);
    ClearAddonPiece();
    m_oSegments.DeleteAll();
}
