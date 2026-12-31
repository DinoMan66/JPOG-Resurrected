// TTerrainInterface::SetLODDetail: sets the level-of-detail distances for a detail setting (0 lowest, 2 highest)
// and drops every section's mesh, strata and shadow so that they are built again.
// Its own file: it calls the Deactivate functions out of line (TU-split rule).
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"

namespace Toshi {

void __stdcall TTerrainInterface::SetLODDetail(TERRAINLOD lod)
{
    sm_eLOD = lod;
    switch (lod)
    {
    case 0:
        sm_fLowLODDist = 80.0f;
        sm_fLev2LODDist = 40.0f;
        sm_fLev1LODDist = 0.0f;
        sm_fLowLODHeightChange = 2.0f;
        sm_fLowMountLODDist = 120.0f;
        sm_fLev2MountLODDist = 0.0f;
        sm_fLev1MountLODDist = 0.0f;
        sm_fMountainBounds = 4.0f;
        sm_fWaterHeight = 2.1f;
        break;
    case 1:
        sm_fLowLODDist = 110.0f;
        sm_fLev2LODDist = 60.0f;
        sm_fLev1LODDist = 30.0f;
        sm_fLowLODHeightChange = 2.0f;
        sm_fLowMountLODDist = 100000000.0f;
        sm_fLev2MountLODDist = 140.0f;
        sm_fLev1MountLODDist = 100.0f;
        sm_fMountainBounds = 4.0f;
        sm_fWaterHeight = 2.1f;
        break;
    case 2:
        sm_fLowLODDist = 220.0f;
        sm_fLev2LODDist = 120.0f;
        sm_fLev1LODDist = 80.0f;
        sm_fLowLODHeightChange = 2.0f;
        sm_fLowMountLODDist = 100000000.0f;
        sm_fLev2MountLODDist = 170.0f;
        sm_fLev1MountLODDist = 130.0f;
        sm_fMountainBounds = 4.0f;
        sm_fWaterHeight = 2.1f;
        break;
    }

    TTerrainInterface* pTerrain = ms_pTerrainInterface;
    if (pTerrain && pTerrain->m_pHeightField)
    {
        for (unsigned int x = 0; x < pTerrain->m_pHeightField->GetFieldSectionsX(); x++)
        {
            for (unsigned int z = 0; z < pTerrain->m_pHeightField->GetFieldSectionsZ(); z++)
            {
                TTerrainSection* pSection = pTerrain->GetSection(x, z);
                pTerrain->DeactivateTerrainSectionMesh(pSection);
                pTerrain->DeactivateTerrainSectionStrata(pSection);
                pTerrain->DeactivateTerrainSectionShadow(pSection);
            }
        }
    }
}

} // namespace Toshi
