// Z:\Toshi\Source\TTerrain\TTerrainDecal.cpp - decals laid over the terrain, cut into one
// TTerrainDecalSection per terrain section they cover.
// Not written yet: ~TTerrainDecal, the polygon clipping and mesh building, TTerrainDecalSection::Invalidate.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"

namespace Toshi {

void TTerrainDecal::Invalidate()
{
    for (TTerrainDecalSection* pSection = m_pSections; pSection; pSection = pSection->m_pNextInDecal)
        pSection->Invalidate();
}

TTerrainDecalSection::TTerrainDecalSection(TTerrainSection* pSection, TTerrainDecal* pDecal)
    : m_pNextInDecal(0), m_unk0C(false), m_pSection(pSection), m_unk14(false), m_unk18(0),
      m_pDecal(pDecal), m_iLOD(0)
{
    if (pSection)
        m_iLOD = pSection->GetLOD();
}

void TTerrainDecalSection::BuildMeshesFromPolyList()
{
    Invalidate();
}

void TTerrainDecalSection::SortDecalsByMaterial()
{
}

// signed distance of a point from a 2D line given as (normal x, normal y, distance)
float __stdcall TTerrainDecalSection::DistPointTo2DPlane(TVector2* point, TVector3* plane)
{
    return point->x * plane->x + point->y * plane->y - plane->z;
}

} // namespace Toshi
