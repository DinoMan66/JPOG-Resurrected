// TGrassShaderHAL: the constructor and the end of the first mesh type (TU-split rule, MATCHING_NOTES).
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TNewDelete.h"
#include "TIndexPoolResourceInterface.h"
#include "TVertexPoolResourceInterface.h"

namespace Toshi {

TGrassShaderHAL::TGrassShaderHAL()
    : m_dwVertexShader(0xFFFFFFFF), m_dwPixelShader(0xFFFFFFFF), m_oOrderTable(this, 1000, 5000), m_pGrassMaterial(0), m_pGrassTexture(0), m_fAlphaNear(60.0f)
    , m_fAlphaFar(90.0f), m_bGrass(true), m_bLightScattering(true), m_pType1VertexPool(0), m_pType1IndexPool(0), m_pType1Centres(0)
{
    TGrassShaderHAL::SetAlphaNear(m_fAlphaNear);
    TGrassShaderHAL::SetAlphaFar(m_fAlphaFar);
}

void TGrassShaderHAL::DestroyMeshType1()
{
    InvalidateMeshType1();
    if (m_pType1IndexPool != 0) {
        m_pType1IndexPool->DestroyResource();
        m_pType1IndexPool = 0;
    }
    if (m_pType1VertexPool != 0) {
        m_pType1VertexPool->DestroyResource();
        m_pType1VertexPool = 0;
    }
    if (m_pType1Centres != 0) {
        delete[] m_pType1Centres;
        m_pType1Centres = 0;
    }
}

} // namespace Toshi
