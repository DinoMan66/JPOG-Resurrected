// ABuildPlacementState: placing the building.
#include "ABuildPlacementState.h"
#include "AUnitBuilding.h"
#include "TTerrainInterface.h"
#include "AUnitManager.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"

extern const Toshi::TVector3 g_8c5764;     // the colour of the decals of a building that waits for its partner

AUnitBuilding* ABuildPlacementState::PlaceThing(bool& placed)
{
    AUnitBuilding* building = 0;
    placed = false;
    if (m_pPlacement == &m_oPlacement || m_oPlacement.m_oUnitName.IsEmpty())
    {
        building = PlaceBuilding();
        if (m_pPlacement == &m_oPlacement)
        {
            m_pPlacement = &m_oGhostPlacement;
            m_unk114 = false;
            AUnitBuilding::LinkBuildings(*building, *PlaceBuilding());
        }
        placed = true;
        return building;
    }
    for (int i = 0; i < m_pPlacement->m_iNumDecals; i++)
    {
        Toshi::TTerrainDecal* decal = m_pPlacement->m_ppDecals[i];
        if (decal)
        {
            decal->SetColour(g_8c5764);
            m_pPlacement->m_ppDecals[i]->SetZBias(3);
        }
    }
    m_pPlacement = &m_oPlacement;
    m_unk114 = false;
    if (LoadTraits())
    {
        CreateDecalArray();
    }
    return building;
}

void ABuildPlacementState::GetRotatedUV(int rotation, Toshi::TVector2*const uv)
{
    switch (rotation)
    {
    case 0:
        uv[0].x = 0.0f;
        uv[0].y = 0.0f;
        uv[1].x = 1.0f;
        uv[1].y = 0.0f;
        uv[2].x = 1.0f;
        uv[2].y = 1.0f;
        uv[3].x = 0.0f;
        uv[3].y = 1.0f;
        break;
    case 1:
        uv[1].x = 0.0f;
        uv[1].y = 0.0f;
        uv[2].x = 1.0f;
        uv[2].y = 0.0f;
        uv[3].x = 1.0f;
        uv[3].y = 1.0f;
        uv[0].x = 0.0f;
        uv[0].y = 1.0f;
        break;
    case 2:
        uv[2].x = 0.0f;
        uv[2].y = 0.0f;
        uv[3].x = 1.0f;
        uv[3].y = 0.0f;
        uv[0].x = 1.0f;
        uv[0].y = 1.0f;
        uv[1].x = 0.0f;
        uv[1].y = 1.0f;
        break;
    case 3:
        uv[3].x = 0.0f;
        uv[3].y = 0.0f;
        uv[0].x = 1.0f;
        uv[0].y = 0.0f;
        uv[1].x = 1.0f;
        uv[1].y = 1.0f;
        uv[2].x = 0.0f;
        uv[2].y = 1.0f;
        break;
    }
}

AUnitBuilding* ABuildPlacementState::PlaceBuilding()
{
    if (m_pPlacement->m_iBlocked)
    {
        return 0;
    }
    AUnitManager* unitManager = AUnitManager::GetUnitManager();
    Toshi::TVector3 position;
    PrePlaceBuilding(position);
    AUnit* unit = unitManager->CreateUnit(unitManager->GetUnitType(static_cast<const char*>(m_pPlacement->m_oUnitName)), position, AUnitBuilding::ConvertFacingToVector(static_cast<AUnitBuilding::FacingDirection>(static_cast<signed char>(m_pPlacement->m_ucFacing))));
    PostPlaceBuilding(unit, position);
    return static_cast<AUnitBuilding*>(unit);
}
