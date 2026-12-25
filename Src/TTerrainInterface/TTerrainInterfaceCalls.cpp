// TTerrainInterface: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TTerrainShader.h"
#include "TNewDelete.h"
#include "TMath.h"

namespace Toshi {

void TTerrainInterface::ResetSections()
{
    for (unsigned int i = 0; i < m_pHeightField->GetFieldSectionsX() * m_pHeightField->GetFieldSectionsZ(); i++)
    {
        TTerrainSection* section = m_pSections + i;
        DeactivateTerrainSectionMesh(section);
        DeactivateTerrainSectionStrata(section);
        DeactivateTerrainSectionShadow(section);
        m_pSections[i].SetBounds(-1, -1);
        m_pSections[i].SetDirty(true);
    }
}

// With no free mesh, the mesh of the oldest section in the first list (or else the first
// section of the second list) is taken back.
TTerrainMeshEx* TTerrainInterface::GetFreeMesh()
{
    TTerrainMeshEx* pMesh = m_oFreeMeshes.RemoveHead();
    if (pMesh)
        return pMesh;

    TTerrainSection* pSection;
    if (!m_unkA0[0].IsEmpty())
        pSection = m_unkA0[0].Tail();
    else if (!m_unkA0[1].IsEmpty())
        pSection = m_unkA0[1].Head();
    else
        return 0;

    DeactivateTerrainSectionMesh(pSection);
    return m_oFreeMeshes.RemoveHead();
}

} // namespace Toshi
