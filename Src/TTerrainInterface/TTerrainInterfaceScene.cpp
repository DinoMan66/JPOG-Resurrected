// TTerrainInterface: what happens at the start of every frame.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"

namespace Toshi {

extern int s_iNumThrashedStrata;                                          // 0x10012524
extern int s_iNumThrashedShadow;                                          // 0x10012528

// The sections of the last frame move one list down, and a new time stamp marks those of this frame. When the stamp
// wraps around, the old stamps are cleared.
bool __stdcall TTerrainInterface::BeginSceneCallback(TTerrainInterface* pTerrain, TRenderInterface* pRenderer,
                                                     TRenderInterface::BeginSceneEvent* pEvent)
{
    pTerrain->m_unkA0.InsertListHead(pTerrain->m_unkA8);
    pTerrain->m_unkA8.InsertListHead(pTerrain->m_unkB0);
    pTerrain->m_iActiveMeshCount = 0;
    pTerrain->m_unk0C = false;
    if (++pTerrain->m_uiTimeStamp == 0)
    {
        pTerrain->m_uiTimeStamp = 1;
        for (TTerrainSection* pSection = pTerrain->m_unkA8.Begin(); pSection != pTerrain->m_unkA8.End(); pSection = pSection->Next())
        {
            pSection->SetTimeStamp(0);
        }
        for (TTerrainSection* pOldSection = pTerrain->m_unkA0.Begin(); pOldSection != pTerrain->m_unkA0.End(); pOldSection = pOldSection->Next())
        {
            pOldSection->SetTimeStamp(0);
        }
        for (GrassMeshCacheEntry* pGrass = pTerrain->m_oFreeGrassMeshes.Begin(); pGrass != pTerrain->m_oFreeGrassMeshes.End(); pGrass = pGrass->Next())
        {
            pGrass->m_uiTimeStamp = 0;
        }
    }
    s_iNumThrashedStrata = 0;
    s_iNumThrashedShadow = 0;
    return true;
}

} // namespace Toshi
