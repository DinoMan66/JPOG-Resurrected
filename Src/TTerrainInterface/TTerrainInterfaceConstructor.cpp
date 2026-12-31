// TTerrainInterface's constructor: the empty buffer lists, the cache sizes, the section texture coordinates and the
// height cache of 19 x 19 samples.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TMemory.h"
#include "TNewDelete.h"

namespace Toshi {

TTerrainInterface::TTerrainInterface()
    : m_uiTimeStamp(1), m_iActiveMeshCount(0), m_unk0C(false), m_pHeightField(0), m_pSectionTree(0), m_pSections(0),
      m_uiMaxStrata(s_ui32DefaultStrataBufferCacheSize), m_uiMaxShadow(s_ui32DefaultShadowBufferCacheSize),
      m_iNumUsedStrata(0), m_iNumUsedShadow(0), m_uiCachedSectionX(-1), m_uiCachedSectionZ(-1), m_pTerrainShader(0),
      m_unkF8(0), m_bRenderEnvMap(false), m_pWaterShader(0)
{
    ms_pTerrainInterface = this;
    m_pMeshCache = 0;
    m_pGrassMeshCache = 0;
    s_ui32DefaultStrataBufferCacheSize = 1;
    s_ui32DefaultShadowBufferCacheSize = 1;
    s_ui32DefaultGrassMeshCacheSize = 350;
    m_uiMaxStrata = 1;
    m_uiMaxShadow = 1;
    for (unsigned int z = 0; z < 17; z++)
    {
        for (unsigned int x = 0; x < 17; x++)
        {
            s_avSectionUV[z * 17 + x].x = x * 0.0625f;
            s_avSectionUV[z * 17 + x].y = z * 0.0625f;
        }
    }
    m_oSunColour.x = 0.7f;
    m_oSunColour.y = 0.7f;
    m_oSunColour.z = 0.7f;
    m_oAmbientColour.x = 0.3f;
    m_oAmbientColour.y = 0.3f;
    m_oAmbientColour.z = 0.3f;
    for (int i = 0; i < 7; i++)
    {
        m_apMaterials[i] = 0;
    }
    for (int j = 0; j < 16; j++)
    {
        m_aoUVMatrices[j].Identity();
    }
    m_pGrassShader = 0;
    m_uiHeightCacheWidth = 19;
    m_pHeightCache = static_cast<float*>(tmemalign(64, m_uiHeightCacheWidth * m_uiHeightCacheWidth * sizeof(float)));
    m_unk78 = 0;
}

} // namespace Toshi
