// TGrassShaderHAL: creation, and the texture of the grass.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TNewDelete.h"
#include "TRenderD3DInterface.h"
#include "TTerrainInterface.h"
#include "TTextureFactory.h"
#include "TTextureResource.h"
#include "TVertexFactoryResourceInterface.h"

namespace Toshi {

inline void TGrassShaderHAL::LoadGrassTexture()
{
    TTextureFactory* textureFactory = static_cast<TTextureFactory*>(m_pRenderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(18)));
    if (m_pGrassTexture)
    {
        m_pGrassTexture->DestroyResource();
        m_pGrassTexture = 0;
        TRenderInterface::GetRenderer()->FlushDyingResources();
    }
    if (m_bHighEndGrass == true)
    {
        m_pGrassTexture = textureFactory->CreateTextureFromFile("Data/Terrain/GrassType1_128.dds", 0);
    }
    else
    {
        m_pGrassTexture = textureFactory->CreateTextureFromFile("Data/Terrain/GrassType1low_128.dds", 0);
    }
    m_pGrassTexture->Validate();
    m_pGrassMaterial->SetTexture(0, m_pGrassTexture);
}

bool TGrassShaderHAL::Create(TTerrainInterface* terrain)
{
    TRenderD3DInterface* renderer = static_cast<TRenderD3DInterface*>(m_pRenderer);
    m_pTerrain = terrain;
    m_bHighEndGrass = HighEndGrassCapable();
    if (!m_bHighEndGrass)
    {
        m_bLightScattering = false;
    }
    TVertexFactoryFormat format;
    m_pVertexFactory = static_cast<TVertexFactoryResourceInterface*>(renderer->CreateResource(TClass::Find("TVertexFactoryResource", 0), "VFGRASSS", renderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(0))));
    format.m_uiNumStreams = 1;
    format.m_aStreamFormats[0].m_uiVertexSize = 20;
    format.m_aStreamFormats[0].m_uiUnk = 0;
    m_pVertexFactory->Create(&format, 0x400, 0);
    m_pIndexFactory = renderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(6));
    m_pGrassMaterial = CreateMaterial(0);
    m_pGrassMaterial->Create();
    if (renderer->GetD3DDevice())
    {
        LoadGrassTexture();
    }
    else
    {
        m_pGrassMaterial->SetTexture(0, 0);
    }
    m_pGrassMaterial->SetFlag(1, true);
    CreateMeshType1();
    EnableGrass(true);
    return f100119b0(terrain);
}

void TGrassShaderHAL::ResetGrass(TTerrainInterface* terrain)
{
    m_pTerrain = terrain;
    SetAlphaNear(60.0f);
    SetAlphaFar(90.0f);
    if (!m_pGrassMaterial)
    {
        m_pGrassMaterial = CreateMaterial(0);
        m_pGrassMaterial->Create();
    }
    if (m_pGrassMaterial && static_cast<TRenderD3DInterface*>(m_pRenderer)->GetD3DDevice())
    {
        LoadGrassTexture();
    }
}

} // namespace Toshi
