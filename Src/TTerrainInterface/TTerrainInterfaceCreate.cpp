// TTerrainInterface::Create: the height field, the sections, the shaders and the caches of meshes.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TKernelInterface.h"
#include "TTerrainMesh.h"
#include "TTerrainShader.h"
#include "TNewDelete.h"

namespace Toshi {

// Takes the time since the last call; Create does it around each of its steps and nothing uses the result.
// name: guess
static inline void MeasureStep(THPTimer& timer)
{
    timer.Update();
    timer.GetCurrent();
}

// Puts a resource behind the others with the same parent, so that it is drawn after them.
// name: guess (inlined fourteen times in Create)
static inline void DrawLast(TRenderInterface* pRenderer, TResource* pResource)
{
    if (pResource)
    {
        pRenderer->SetAsLastChild(pResource);
    }
}

void TTerrainInterface::Create(TClass& heightFieldClass, unsigned int sectionsX, unsigned int sectionsZ,
                               TRenderInterface* pRenderer, const char* pName)
{
    THPTimer timer;
    MeasureStep(timer);
    m_pRenderer = pRenderer;
    m_pHeightField = static_cast<THeightField*>(heightFieldClass.CreateObject());
    if (m_pHeightField)
    {
        m_pHeightField->Create(sectionsX, sectionsZ);
    }
    MeasureStep(timer);

    MeasureStep(timer);
    m_pSections = new TTerrainSection[sectionsX * sectionsZ];
    for (unsigned int z = 0; z < sectionsZ; z++)
    {
        for (unsigned int x = 0; x < sectionsX; x++)
        {
            m_pSections[z * sectionsX + x].SetPos(x, z);
        }
    }
    MeasureStep(timer);

    MeasureStep(timer);
    m_pSectionTree = new TTerrainSectionTree(this);
    MeasureStep(timer);

    if (pRenderer)
    {
        MeasureStep(timer);
        m_oBeginSceneListener.Connect(pRenderer->GetBeginSceneEmitter(), this, BeginSceneCallback, 0);

        m_pTerrainShader = static_cast<TTerrainShader*>(m_pRenderer->FindOrphanedResource("SHTERRAIN", 0));
        if (!m_pTerrainShader)
        {
            TResource* pShaders = pRenderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(7));
            m_pTerrainShader = static_cast<TTerrainShader*>(
                pRenderer->CreateResource(TClass::Find("TTerrainShaderHAL", 0), "SHTERRAIN", pShaders));
            m_pTerrainShader->Create();
        }
        m_pTerrainShader->m_pTerrain = this;

        // The high end shader computes the strata and shadows itself and needs only one buffer of each.
        if (m_pTerrainShader->IsHighEndTerrain() == true)
        {
            s_ui32DefaultStrataBufferCacheSize = 1;
            s_ui32DefaultShadowBufferCacheSize = 1;
            s_ui32DefaultGrassMeshCacheSize = 350;
            s_ui32DefaultMeshBufferCacheSize = 3969;
        }
        else
        {
            s_ui32DefaultStrataBufferCacheSize = 400;
            s_ui32DefaultShadowBufferCacheSize = 400;
            s_ui32DefaultGrassMeshCacheSize = 350;
            s_ui32DefaultMeshBufferCacheSize = 900;
        }
        m_uiMaxStrata = s_ui32DefaultStrataBufferCacheSize;
        m_uiMaxShadow = s_ui32DefaultShadowBufferCacheSize;
        m_unkF8 = pRenderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(8));

        TTerrainShader* pTerrainShader = m_pTerrainShader;
        pTerrainShader->SetSkySize(20, 20, 80.0f, 145.0f);
        pTerrainShader->SetWaterSize(24, 40, 0.5f, 0.5f);
        pTerrainShader->SetSunTheta(1.28f);
        pTerrainShader->SetSunIntensity(1.0f);
        pTerrainShader->SetBetaRayMult(2.0f);
        pTerrainShader->SetBetaMieMult(1.7f);
        pTerrainShader->SetInscatteringMult(2.25f);
        pTerrainShader->SetHG(-0.2f);
        MeasureStep(timer);

        MeasureStep(timer);
        for (int i = 0; i < 7; i++)
        {
            m_apMaterials[i] = m_pTerrainShader->CreateMaterial(0);
            m_apMaterials[i]->Create();
        }
        MeasureStep(timer);

        MeasureStep(timer);
        m_pMeshCache = new TTerrainMeshEx[s_ui32DefaultMeshBufferCacheSize];
        m_pGrassMeshCache = new GrassMeshCacheEntry[s_ui32DefaultGrassMeshCacheSize];
        for (unsigned int mesh = 0; mesh < s_ui32DefaultMeshBufferCacheSize; mesh++)
        {
            m_pMeshCache[mesh].m_pMesh = m_pTerrainShader->CreateMesh(0);
            m_pMeshCache[mesh].m_pMesh->SetMaterial(m_apMaterials[0]);
            m_pMeshCache[mesh].m_pMesh->Create(0x12, 17 * 17, 48);
            m_oFreeMeshes.InsertTail(&m_pMeshCache[mesh]);
        }
        MeasureStep(timer);

        MeasureStep(timer);
        m_pGrassShader = static_cast<TGrassShader*>(m_pRenderer->FindOrphanedResource("SHGRASS", 0));
        if (!m_pGrassShader)
        {
            TResource* pShaders = pRenderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(7));
            m_pGrassShader = static_cast<TGrassShader*>(
                pRenderer->CreateResource(TClass::Find("TGrassShaderHAL", 0), "SHGRASS", pShaders));
            m_pGrassShader->Create(this);
        }
        else
        {
            m_pGrassShader->ResetGrass(this);
        }
        MeasureStep(timer);

        for (unsigned int grass = 0; grass < s_ui32DefaultGrassMeshCacheSize; grass++)
        {
            TGrassMesh* pGrassMesh = m_pGrassShader->CreateMesh(0);
            pGrassMesh->Create(0, TVector3::VEC_ZERO);
            m_pGrassMeshCache[grass].m_pMesh = pGrassMesh;
            m_oFreeGrassMeshes.InsertTail(&m_pGrassMeshCache[grass]);
        }

        m_pWaterShader = static_cast<TWaterShader*>(m_pRenderer->FindOrphanedResource("SHSSWATER", 0));
        if (!m_pWaterShader)
        {
            TResource* pShaders = pRenderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(7));
            m_pWaterShader = static_cast<TWaterShader*>(
                pRenderer->CreateResource(TClass::Find("TWaterShaderHAL", 0), "SHSSWATER", pShaders));
            m_pWaterShader->Create(this);
        }
        m_pWaterShader->vf15(this);

        // the order that the shaders are drawn in
        pRenderer->FindOrphanedResource("Shaders", 0);
        TResource* pSystemShader8 = pRenderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(8));
        TResource* pSystemShader9 = pRenderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(9));
        TResource* pSystemShader11 = pRenderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(11));
        TResource* pSpriteShader = pRenderer->FindOrphanedResource("SHSPRITE", 0);
        if (m_pTerrainShader->IsHighEndTerrain() == true)
        {
            DrawLast(pRenderer, m_pTerrainShader);
            DrawLast(pRenderer, pSystemShader9);
            DrawLast(pRenderer, m_pWaterShader);
            DrawLast(pRenderer, m_pGrassShader);
            DrawLast(pRenderer, pSystemShader8);
            DrawLast(pRenderer, pSystemShader11);
            DrawLast(pRenderer, pSpriteShader);
        }
        else
        {
            DrawLast(pRenderer, m_pTerrainShader);
            DrawLast(pRenderer, m_pWaterShader);
            DrawLast(pRenderer, pSystemShader9);
            DrawLast(pRenderer, m_pGrassShader);
            DrawLast(pRenderer, pSystemShader8);
            DrawLast(pRenderer, pSystemShader11);
            DrawLast(pRenderer, pSpriteShader);
        }
        TTerrainDecalMesh::Create();
    }
}

} // namespace Toshi
