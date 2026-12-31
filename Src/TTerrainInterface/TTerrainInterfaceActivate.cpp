// TTerrainInterface::ActivateTerrainSection: gets a section ready to be drawn - its mesh, its grass and its buffers - and draws it.
#define TTERRAININTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TRenderContext.h"
#include "TTerrainInterface.h"
#include "TTerrainMesh.h"
#include "TTerrainShader.h"

namespace Toshi {

extern float g_10012164;                    // sections lower than this can be under the water (2.2)
extern unsigned short g_10012180[17 * 17];  // the place of each point in the vertex buffer (GetVRemapTable)
extern signed char g_10012400[17 * 17];     // the heights of the section that is being built

// The vertices of the terrain without the high end shaders, with one and with two textures
struct TerrainVertex
{
    TVector3 m_oPosition;
    TVector2 m_oTexCoord;
};

struct TerrainDetailVertex
{
    TVector3 m_oPosition;
    TVector2 m_oTexCoord;
    TVector2 m_oDetailTexCoord;
};

TTerrainSection* TTerrainInterface::ActivateTerrainSection(unsigned int x, unsigned int z, TTerrainSection* pSection, TVector3* pPos)
{
    if (!pSection)
        pSection = GetSection(x, z);
    if (!pSection)
        return pSection;
    unsigned short lod = 0;
    if (pPos)
        lod = pSection->ComputePackedLOD(*this, *pPos);
    // The environment map does not need the sections that lie wholly above or below the surface
    if (m_bRenderEnvMap == true && pSection->m_unk0C <= g_10012164
        && (pSection->m_unk08 - pSection->m_unk0C >= 0.0f || pSection->m_unk08 + pSection->m_unk0C <= 0.0f))
        return pSection;
    ComputeAuxBuffer(x, z);

    if (!pSection->m_pMeshList)
    {
        if (m_unk0C)
            return pSection;
        TStrataFieldBuffer* pStrata = CacheStrataBuffer(x, z, pSection);
        TShadowFieldBuffer* pShadow = CacheShadowBuffer(x, z, pSection);
        if (pStrata)
        {
            signed char min;
            signed char max;
            pSection->GetBounds(min, max);
            if (min < 0 && max < 0)
            {
                pStrata->f1000bfe0(min, max);
                pSection->SetBounds(min, max);
            }
            if (pShadow)
            {
                TTerrainMeshEx* pMesh = GetFreeMesh();
                if (!pMesh)
                {
                    DeactivateTerrainSectionMesh(pSection);
                    IncreaseVertexCacheTStamp();
                    m_unk0C = true;
                    return pSection;
                }
                TTerrainMesh::LockBuffer buffer;
                TVector3 position((float)(x * 16), 0.0f, (float)(z * 16));
                pMesh->m_pSection = pSection;
                pMesh->m_pNextInSection = pSection->m_pMeshList;
                pSection->m_pMeshList = pMesh;
                m_pHeightField->GetSectionDataRaw(x, z, position.y, g_10012400);
                pMesh->m_pMesh->SetPosition(position);
                pMesh->m_pMesh->vf22(pSection->m_unk10 <= 0.0f);
                if (pMesh->m_pMesh->Lock(&buffer))
                {
                    if (m_pTerrainShader->IsHighEndTerrain())
                    {
                        // The vertex shader gets the height, the layer and the light in one number
                        unsigned int* pVertices = reinterpret_cast<unsigned int*>(buffer.m_oVertices.m_apStreams[0]);
                        for (unsigned int i = 0; i < 17 * 17; i++)
                        {
                            pVertices[g_10012180[i]] = (pShadow->m_aucShadow[i] << 24) | (pShadow->m_aucShadow2[i] << 16)
                                | ((g_10012400[i] + 128) << 8) | pStrata->m_aucStrata[i];
                        }
                    }
                    else if (m_pTerrainShader->IsTerrainDetailPass())
                    {
                        TerrainDetailVertex* pVertices = reinterpret_cast<TerrainDetailVertex*>(buffer.m_oVertices.m_apStreams[0]);
                        float detailX = position.x - ((int)position.x & ~15);
                        float detailZ = position.z - ((int)position.z & ~15);
                        int point = 0;
                        for (unsigned int row = 0; row < 17; row++)
                        {
                            for (unsigned int column = 0; column < 17; column++)
                            {
                                TerrainDetailVertex& vertex = pVertices[g_10012180[point]];
                                vertex.m_oPosition.x = position.x + column;
                                vertex.m_oPosition.y = -(float)g_10012400[point] * 0.125f - position.y;
                                vertex.m_oPosition.z = position.z + row;
                                vertex.m_oTexCoord.x = (column + position.x) * (1.0f / 1024.0f);
                                vertex.m_oTexCoord.y = (position.z + row) * (1.0f / 1024.0f);
                                vertex.m_oDetailTexCoord.x = (column + detailX) * (1.0f / 16.0f);
                                vertex.m_oDetailTexCoord.y = (row + detailZ) * (1.0f / 16.0f);
                                point++;
                            }
                        }
                    }
                    else
                    {
                        TerrainVertex* pVertices = reinterpret_cast<TerrainVertex*>(buffer.m_oVertices.m_apStreams[0]);
                        int point = 0;
                        for (unsigned int row = 0; row < 17; row++)
                        {
                            for (unsigned int column = 0; column < 17; column++)
                            {
                                TerrainVertex& vertex = pVertices[g_10012180[point]];
                                vertex.m_oPosition.x = position.x + column;
                                vertex.m_oPosition.y = -(float)g_10012400[point] * 0.125f - position.y;
                                vertex.m_oPosition.z = position.z + row;
                                vertex.m_oTexCoord.x = (column + position.x) * (1.0f / 1024.0f);
                                vertex.m_oTexCoord.y = (position.z + row) * (1.0f / 1024.0f);
                                point++;
                            }
                        }
                    }
                    pMesh->m_pMesh->Unlock(17 * 17, 0);
                }
            }
        }
    }

    pSection->Remove();
    pSection->SetTimeStamp(m_uiTimeStamp);
    m_unkB0.InsertHead(pSection);
    if (pSection->m_pMeshList && pSection->m_pMeshList->m_pMesh)
        pSection->m_pMeshList->m_pMesh->vf18(lod);
    if (!m_bRenderEnvMap)
        pSection->m_oDecalMesh.Render(pSection);

    if ((pSection->m_uiFlags & 0x200) && (m_pGrassShader->IsGrass() == true || !m_pTerrainShader->IsHighEndTerrain()))
    {
        // The section is dirty: which of its parts have grass, and new textures
        unsigned int grassMask = ComputeGrassMask(pSection);
        if (grassMask >= 15)
            pSection->m_uiFlags &= ~0x100;
        else
            pSection->m_uiFlags |= 0x100;
        TTerrainMeshEx* pMesh = pSection->m_pMeshList;
        if (pMesh->m_pMesh)
        {
            TStrataFieldBuffer* pStrata = CacheStrataBuffer(x, z, pSection);
            TShadowFieldBuffer* pShadow = CacheShadowBuffer(x, z, pSection);
            if (pStrata && pShadow)
            {
                pSection->SetDirty(false);
                m_pTerrainShader->RenderToTexture(pMesh->m_pMesh, grassMask, pStrata->m_aucStrata, pShadow->m_aucShadow2, pShadow->m_aucShadow);
            }
        }
    }

    if (!pSection->m_pGrassMesh && pPos)
    {
        // Near sections get the grass mesh that has not been drawn for the longest time
        unsigned int centreX = x * 16 + 8;
        unsigned int centreZ = z * 16 + 8;
        TVector3 centre((float)centreX, 0.0f, (float)centreZ);
        centre.y = -m_pHeightField->GetHeight(centreX, centreZ);
        float distanceSq = TVector3::DistanceSq(centre, *pPos);
        float alphaFar = m_pGrassShader->GetAlphaFar();
        if (distanceSq < alphaFar * alphaFar && m_pGrassShader->IsGrass())
        {
            GrassMeshCacheEntry* pEntry = m_oFreeGrassMeshes.Tail();
            if (pEntry->m_uiTimeStamp != m_uiTimeStamp)
            {
                if (pEntry->m_pSection)
                    pEntry->m_pSection->m_pGrassMesh = 0;
                pEntry->m_pSection = pSection;
                pSection->m_pGrassMesh = reinterpret_cast<TTerrainGrassMesh*>(pEntry);
                pEntry->Remove();
                pEntry->m_uiTimeStamp = m_uiTimeStamp;
                m_oFreeGrassMeshes.InsertHead(pEntry);
                TGrassMesh* pGrassMesh = pEntry->m_pMesh;
                pGrassMesh->SetPosition(TVector3(x * 16.0f, 0.0f, z * 16.0f));

                // The mesh is built with the finest or the coarsest detail; the section keeps its own
                unsigned int oldLOD = pSection->m_uiSystemFlags & 3;
                unsigned int grassLOD = pSection->m_unk0C > 2.2f ? 3 : 0;
                pSection->m_uiSystemFlags = (pSection->m_uiSystemFlags & 0xFFC) | grassLOD | TTerrainSection::sm_ui32Counter;
                pGrassMesh->Invalidate();
                pGrassMesh->Validate();
                pSection->m_uiSystemFlags = (pSection->m_uiSystemFlags & 0xFFC) | oldLOD | TTerrainSection::sm_ui32Counter;
            }
        }
    }

    if (m_pTerrainShader->IsHighEndTerrain() == true)
    {
        DeactivateTerrainSectionShadow(pSection);
        DeactivateTerrainSectionStrata(pSection);
    }

    TRenderContext* pContext = m_pRenderer->GetCurrentRenderContext();
    int clipFlags = pContext->GetClipFlags();
    pContext->SetClipFlags(pSection->m_uiFlags & 0x3F);
    for (TTerrainMeshEx* pMesh = pSection->m_pMeshList; pMesh; pMesh = pMesh->m_pNextInSection)
    {
        pMesh->m_pMesh->Render();
        m_iActiveMeshCount++;
    }
    if (!m_bRenderEnvMap)
        pSection->RenderDecals();
    bool bGrass = (pSection->m_uiFlags & 0x100) ? true : false;
    if (bGrass == true && m_pGrassShader->IsGrass())
    {
        GrassMeshCacheEntry* pEntry = reinterpret_cast<GrassMeshCacheEntry*>(pSection->m_pGrassMesh);
        if ((m_bRenderEnvMap != true || pSection->m_unk10 <= 0.0f) && pEntry)
        {
            pEntry->m_pMesh->SetSectionFlags(pSection->m_uiFlags);
            pEntry->m_pMesh->Render();
            pEntry->Remove();
            pEntry->m_uiTimeStamp = m_uiTimeStamp;
            m_oFreeGrassMeshes.InsertHead(pEntry);
        }
    }
    pContext->SetClipFlags(clipFlags);
    return pSection;
}

} // namespace Toshi
