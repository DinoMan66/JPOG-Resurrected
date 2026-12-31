// TTerrainInterface: the buffers for the strata and the light of the sections that are drawn.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TNewDelete.h"
#include "TTerrainShader.h"

namespace Toshi {

int s_iNumThrashedStrata;                                          // 0x10012524
int s_iNumThrashedShadow;                                          // 0x10012528

// The section keeps its buffer until another one needs it more. A section that is dirty gets the finest detail.
TStrataFieldBuffer* TTerrainInterface::CacheStrataBuffer(unsigned int x, unsigned int z, TTerrainSection* pSection)
{
    TStrataFieldBuffer* pBuffer = pSection->GetStrataBuffer();
    if (pBuffer)
    {
        if (!m_pTerrainShader->IsHighEndTerrain() && (pSection->GetFlags() & 0x200) && pBuffer->m_ucLOD != 0)
        {
            ComputeStrataBuffer(*pBuffer, x, z, 0, pBuffer->m_ucLOD);
            pBuffer->m_ucLOD = 0;
        }
        pBuffer->Remove();
        m_oUsedStrataBuffers.InsertHead(pBuffer);
    }
    else
    {
        pBuffer = m_oFreeStrataBuffers.RemoveHead();
        if (!pBuffer)
        {
            if (m_iNumUsedStrata < m_uiMaxStrata)
            {
                pBuffer = new TStrataFieldBuffer;
            }
            else
            {
                s_iNumThrashedStrata++;
                DeactivateTerrainSectionStrata(m_oUsedStrataBuffers.Tail()->m_pSection);
                pBuffer = m_oFreeStrataBuffers.RemoveHead();
            }
        }
        if (pBuffer)
        {
            pBuffer->m_ucPosX = x;
            pBuffer->m_ucPosZ = z;
            unsigned int lod = pSection->GetHighestPossibleLOD();
            if (!m_pTerrainShader->IsHighEndTerrain() && (pSection->GetFlags() & 0x200))
            {
                lod = 0;
            }
            ComputeStrataBuffer(*pBuffer, x, z, lod, 0xFF);
            pBuffer->m_ucLOD = lod;
            m_oUsedStrataBuffers.InsertHead(pBuffer);
            m_iNumUsedStrata++;
            pBuffer->m_pSection = pSection;
            pSection->SetStrataBuffer(pBuffer);
        }
    }
    return pBuffer;
}

// The section keeps its buffer until another one needs it more. A section that is dirty gets the finest detail.
TShadowFieldBuffer* TTerrainInterface::CacheShadowBuffer(unsigned int x, unsigned int z, TTerrainSection* pSection)
{
    TShadowFieldBuffer* pBuffer = pSection->GetShadowBuffer();
    if (pBuffer)
    {
        if (!m_pTerrainShader->IsHighEndTerrain() && (pSection->GetFlags() & 0x200) && pBuffer->m_ucLOD != 0)
        {
            ComputeShadowBuffer(*pBuffer, x, z, 0, pBuffer->m_ucLOD);
            pBuffer->m_ucLOD = 0;
        }
        pBuffer->Remove();
        m_oUsedShadowBuffers.InsertHead(pBuffer);
    }
    else
    {
        pBuffer = m_oFreeShadowBuffers.RemoveHead();
        if (!pBuffer)
        {
            if (m_iNumUsedShadow < m_uiMaxShadow)
            {
                pBuffer = new TShadowFieldBuffer;
            }
            else
            {
                s_iNumThrashedShadow++;
                DeactivateTerrainSectionShadow(m_oUsedShadowBuffers.Tail()->m_pSection);
                pBuffer = m_oFreeShadowBuffers.RemoveHead();
            }
        }
        if (pBuffer)
        {
            pBuffer->m_ucPosX = x;
            pBuffer->m_ucPosZ = z;
            unsigned int lod = pSection->GetHighestPossibleLOD();
            if (!m_pTerrainShader->IsHighEndTerrain() && (pSection->GetFlags() & 0x200))
            {
                lod = 0;
            }
            ComputeShadowBuffer(*pBuffer, x, z, lod, 0xFF);
            pBuffer->m_ucLOD = lod;
            m_oUsedShadowBuffers.InsertHead(pBuffer);
            m_iNumUsedShadow++;
            pBuffer->m_pSection = pSection;
            pSection->SetShadowBuffer(pBuffer);
        }
    }
    return pBuffer;
}

} // namespace Toshi
