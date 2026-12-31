// Terrain sections (16x16 blocks of the height field) and their decal meshes.
// Not written yet: CreateDecalSection, ResetCounter.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TSysShaderD3D.h"
#include "TMath.h"

namespace Toshi {

unsigned int TTerrainSection::sm_ui32Counter;

bool TTerrainDecalMesh::sm_bCreated;
TSysMesh** TTerrainDecalMesh::sm_apMeshes;
TMaterial* TTerrainDecalMesh::sm_pNormMaterial;
TMaterial* TTerrainDecalMesh::sm_pAltMaterial;

void __stdcall TTerrainDecalMesh::Destroy()
{
    if (sm_bCreated == true)
    {
        sm_bCreated = false;
        for (int i = 0; i < 16; i++)
            sm_apMeshes[i]->DestroyResource();
        tfree(sm_apMeshes);
        sm_apMeshes = 0;
        sm_pNormMaterial = 0;
        sm_pAltMaterial = 0;
    }
}

TTerrainSection::TTerrainSection()
    : m_uiSystemFlags(0), m_uiFlags(0), m_uiTimeStamp(0), m_pStrataBuffer(0), m_pShadowBuffer(0),
      m_pMeshList(0), m_iBoundsMin(-1), m_iBoundsMax(-1), m_pGrassMesh(0)
{
}

TTerrainSection::~TTerrainSection()
{
    TTerrainDecalSection* pDecalSection = m_oDecalSections.RemoveHead();
    while (pDecalSection)
    {
        delete pDecalSection;
        pDecalSection = m_oDecalSections.RemoveHead();
    }
}

void TTerrainSection::SetDirty(bool bDirty)
{
    if (bDirty == true)
        SetSystemFlags(m_uiFlags | 0x200);
    else
        SetSystemFlags(m_uiFlags & ~0x200);
}

void TTerrainSection::InvalidateDecals()
{
    for (TQList<TTerrainDecalSection>::Iterator it = m_oDecalSections.Begin(); it != TQList<TTerrainDecalSection>::Iterator(m_oDecalSections.End()); ++it)
        it->Invalidate();
}

TTerrainDecal* TTerrainSection::GetDecalWithMaterial(TMaterial* pMaterial)
{
    for (TQList<TTerrainDecalSection>::Iterator it = m_oDecalSections.Begin(); it != TQList<TTerrainDecalSection>::Iterator(m_oDecalSections.End()); ++it)
    {
        if (it->GetMaterial() == pMaterial)
            return it->GetDecal();
    }
    return 0;
}

// replaces the low 10 bits of the flags and keeps the rest
void TTerrainSection::SetSystemFlags(unsigned int flags)
{
    m_uiFlags = (m_uiFlags | 0x3FF) & (flags | 0xFFFFFC00);
}

void TTerrainSection::SetLOD(signed char lod)
{
    m_uiSystemFlags = (m_uiSystemFlags & 0xFFC) | lod | sm_ui32Counter;
}

void TTerrainSection::AddFlags(unsigned int flags)
{
    m_uiFlags |= flags;
}

void TTerrainSection::SetFlags(unsigned int flags)
{
    m_uiFlags = flags;
}

bool TTerrainSection::HasGrass()
{
    if (m_uiFlags & 0x100)
        return true;
    return false;
}

bool TTerrainSection::IsActivated() const
{
    return m_uiTimeStamp == TTerrainInterface::GetTerrainInterface()->m_uiTimeStamp;
}

void TTerrainDecalMesh::SetMasks(unsigned int exitMask, unsigned char blockMask)
{
    m_uiExitMask = exitMask;
    m_ucBlockMask = blockMask;
}

void __stdcall TTerrainDecalMesh::SetMaterials(TMaterial* material, TMaterial* altMaterial)
{
    sm_pNormMaterial = material;
    sm_pAltMaterial = altMaterial;
}

// The highest of the levels of this section and its four neighbours
signed char TTerrainSection::GetHighestCurrentLOD()
{
    signed char lod0 = TMath::Min(m_uiSystemFlags & 3, (m_uiSystemFlags >> 2) & 3);
    signed char lod1 = TMath::Min((m_uiSystemFlags >> 4) & 3, (m_uiSystemFlags >> 6) & 3);
    signed char lod2 = (m_uiSystemFlags >> 8) & 3;
    signed char highest = TMath::Min(lod0, lod2);
    return TMath::Min(lod1, highest);
}

extern int g_1001252c;          // while it is set the counter stands still

// The counter starts again when it wraps round
void __stdcall TTerrainSection::TickLODCounter(TTerrainInterface& terrain)
{
    if (g_1001252c == 0) {
        unsigned int counter = sm_ui32Counter;
        sm_ui32Counter += 0x2000;
        if (counter > sm_ui32Counter) {
            ResetCounter(terrain);
            sm_ui32Counter = 0x2000;
        }
    }
}

} // namespace Toshi
