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
    if (!m_unkA0.IsEmpty())
        pSection = m_unkA0.Tail();
    else if (!m_unkA8.IsEmpty())
        pSection = m_unkA8.Head();
    else
        return 0;

    DeactivateTerrainSectionMesh(pSection);
    return m_oFreeMeshes.RemoveHead();
}

extern unsigned short g_10012180[];

unsigned short* TTerrainInterface::GetVRemapTable()
{
    return g_10012180;
}

void TTerrainInterface::UpdateQuadTree(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1)
{
    m_pSectionTree->f10007e20(x0, z0, x1, z1);
}

void TTerrainInterface::CullTerrain(TPlane* pPlanes, unsigned int numPlanes, TTerrainSection** ppSections, unsigned int maxSections, TPlane* pPlanesOut, int flags)
{
    ppSections[0] = 0;
    if (m_pSectionTree != 0) {
        m_pSectionTree->f10007db0(pPlanes, numPlanes, ppSections, maxSections, pPlanesOut, flags);
    }
}

// The section of the buffer has to be built again
void TTerrainInterface::UnlockBuffer(THeightFieldBuffer* pBuffer)
{
    unsigned int x = pBuffer->m_uiSectionX;
    unsigned int z = pBuffer->m_uiSectionZ;
    TTerrainSection* section = GetSection(x, z);
    DeactivateTerrainSectionMesh(section);
    DeactivateTerrainSectionStrata(section);
    DeactivateTerrainSectionShadow(section);
    section->m_iBoundsMin = -1;
    section->m_iBoundsMax = -1;
    m_pHeightField->UnlockBuffer(pBuffer);
    section->InvalidateDecals();
    m_pSectionTree->f10007e20(x, z, x + 1, z + 1);
}

// The height that the terrain shows at its current level of detail: the section's LOD 0..3 spaces the samples
// 1, 2, 4 or 8 apart, and the height is interpolated over the triangle of those samples that holds the point.
float TTerrainInterface::GetLODHeight(float x, float z) const
{
    unsigned int ix = (unsigned int)x;
    unsigned int iz = (unsigned int)z;
    unsigned char lod = GetSection(ix >> 4, iz >> 4)->GetLOD();
    unsigned int mask = 7 >> (3 - lod);
    ix -= ix & mask;
    iz -= iz & mask;
    int step = 1 << lod;
    float fx = (x - ix) * (1.0f / step);
    float fz = (1.0f / step) * (z - iz);
    float height;
    if (((ix ^ iz) >> lod) & 1)
    {
        float h10 = m_pHeightField->GetHeight(ix + step, iz);
        float h01 = m_pHeightField->GetHeight(ix, iz + step);
        fx = 1.0f - fx;
        if (fz < fx)
        {
            float h00 = m_pHeightField->GetHeight(ix, iz);
            height = h10 - (fz * (h00 - h01) + -fx * (h00 - h10));
        }
        else
        {
            float h11 = m_pHeightField->GetHeight(ix + step, iz + step);
            height = h10 - (-fx * (h01 - h11) + fz * (h10 - h11));
        }
    }
    else
    {
        float h00 = m_pHeightField->GetHeight(ix, iz);
        float h11 = m_pHeightField->GetHeight(ix + step, iz + step);
        if (fz < fx)
        {
            float h10 = m_pHeightField->GetHeight(ix + step, iz);
            height = h00 - (fx * (h00 - h10) + fz * (h10 - h11));
        }
        else
        {
            float h01 = m_pHeightField->GetHeight(ix, iz + step);
            height = h00 - (fx * (h01 - h11) + fz * (h00 - h01));
        }
    }
    return height;
}

// GetLODHeight from the cached heights of the current section (the cache has a border of one sample)
float TTerrainInterface::GetLODHeightFromCache(float x, float z)
{
    int ix = (int)x;
    int iz = (int)z;
    unsigned char lod = GetSection(ix >> 4, iz >> 4)->GetLOD();
    float* cache = GetHeightCache();
    int width = m_uiHeightCacheWidth;
    unsigned int mask = 7 >> (3 - lod);
    ix -= ix & mask;
    iz -= iz & mask;
    int step = 1 << lod;
    int cacheX = ix - m_uiCachedSectionX * 16;
    float fx = (x - ix) * (1.0f / step);
    int cacheZ = iz - m_uiCachedSectionZ * 16;
    int row0 = width * cacheZ;
    float fz = (z - iz) * (1.0f / step);
    int row1 = (cacheZ + step) * m_uiHeightCacheWidth;
    if (((ix ^ iz) >> lod) & 1)
    {
        float h10 = cache[width + row0 + step + cacheX + 1];
        fx = 1.0f - fx;
        if (fz < fx)
        {
            return h10 - ((cache[width + cacheX + row0 + 1] - h10) * -fx +
                          (cache[width + cacheX + row0 + 1] - cache[width + cacheX + row1 + 1]) * fz);
        }
        return h10 - (-fx * (cache[width + cacheX + row1 + 1] - cache[width + row1 + step + cacheX + 1]) +
                      (h10 - cache[width + row1 + step + cacheX + 1]) * fz);
    }
    float h00 = cache[width + cacheX + row0 + 1];
    if (fz < fx)
    {
        return h00 - ((h00 - cache[width + row0 + step + cacheX + 1]) * fx +
                      (cache[width + row0 + step + cacheX + 1] - cache[width + row1 + step + cacheX + 1]) * fz);
    }
    return h00 - ((cache[width + cacheX + row1 + 1] - cache[width + row1 + step + cacheX + 1]) * fx +
                  (h00 - cache[width + cacheX + row1 + 1]) * fz);
}

} // namespace Toshi
