// TTerrainInterface: gives the meshes up when the device is lost, and what depends on the height of the ground.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TMath.h"
#include "TTerrainShader.h"

namespace Toshi {

// Every point of the section is in full light; ASimJPTerrain has the real shadows
void TTerrainInterface::ComputeShadowBuffer(TShadowFieldBuffer& buffer, unsigned int sectionX, unsigned int sectionZ, unsigned int, unsigned int)
{
    unsigned int firstZ = sectionZ * 16;
    unsigned int firstX = sectionX * 16;
    unsigned int index = 0;
    for (unsigned int z = firstZ; z < firstZ + 16; z++)
    {
        for (unsigned int x = firstX; x < firstX + 16; x++)
        {
            buffer.m_aucShadow[index] = 0xFF;
            buffer.m_aucShadow2[index] = 0xFF;
            index++;
        }
    }
}

// The water is as deep as the highest point of the border lies below it: 1.5 to 4.5
void TTerrainInterface::UpdateWaterDepth()
{
    unsigned int lastX = m_pHeightField->GetFieldSizeX() - 1;
    unsigned int lastZ = m_pHeightField->GetFieldSizeZ() - 1;
    float height = m_pHeightField->GetHeight(0u, 0u);
    float borderHeight;
    unsigned int x;
    unsigned int z;
    for (x = 0; x <= lastX; x++)
    {
        borderHeight = m_pHeightField->GetHeight(x, 0u);
        height = TMath::Max(height, borderHeight);
    }
    for (x = 0; x <= lastX; x++)
    {
        borderHeight = m_pHeightField->GetHeight(x, lastZ);
        height = TMath::Max(height, borderHeight);
    }
    for (z = 0; z <= lastZ; z++)
    {
        borderHeight = m_pHeightField->GetHeight(0u, z);
        height = TMath::Max(height, borderHeight);
    }
    for (z = 0; z <= lastZ; z++)
    {
        borderHeight = m_pHeightField->GetHeight(lastX, z);
        height = TMath::Max(height, borderHeight);
    }
    float depth = -height;
    depth = TMath::Max(depth, 1.5f);
    depth = TMath::Min(depth, 4.5f);
    m_pTerrainShader->vf69(0, depth);
}

// name: guess
static inline void DeactivateAllSections()
{
    TTerrainInterface* terrain = TTerrainInterface::GetTerrainInterface();
    if (!terrain || !terrain->GetHeightField())
    {
        return;
    }
    for (unsigned int x = 0; x < terrain->GetHeightField()->GetFieldSectionsX(); x++)
    {
        for (unsigned int z = 0; z < terrain->GetHeightField()->GetFieldSectionsZ(); z++)
        {
            TTerrainSection* section = terrain->GetSection(x, z);
            terrain->DeactivateTerrainSectionMesh(section);
            terrain->DeactivateTerrainSectionStrata(section);
            terrain->DeactivateTerrainSectionShadow(section);
            terrain->GetSection(x, z)->SetDirty(true);
        }
    }
}

bool TTerrainInterface::OnLostDevice()
{
    DeactivateAllSections();
    for (unsigned int i = 0; i < s_ui32DefaultGrassMeshCacheSize; i++)
    {
        if (m_pGrassMeshCache[i].m_pMesh)
        {
            m_pGrassMeshCache[i].m_pMesh->DestroyResource();
            m_pGrassMeshCache[i].m_pMesh = 0;
        }
    }
    return true;
}

bool TTerrainInterface::OnResetDevice()
{
    for (unsigned int i = 0; i < s_ui32DefaultGrassMeshCacheSize; i++)
    {
        if (!m_pGrassMeshCache[i].m_pMesh)
        {
            TGrassMesh* mesh = m_pGrassShader->CreateMesh(0);
            mesh->Create(0, TVector3::VEC_ZERO);
            m_pGrassMeshCache[i].m_pMesh = mesh;
        }
    }
    return true;
}

} // namespace Toshi
