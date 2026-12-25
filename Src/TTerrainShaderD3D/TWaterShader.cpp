// The platform independent water shader, mesh and material (0x15ab0-0x15d60): the bases of
// TWaterShaderHAL, TWaterMeshHAL and TWaterMaterialHAL. Their other virtual functions are not
// written yet.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"

namespace Toshi {

TWaterShader::TWaterShader()
{
    m_unk30 = 0;
    m_unk34 = 0;
    m_unk3C = 0;
    m_pTerrain = 0;
    m_oUnk44 = TVector3::VEC_POSX;
    m_fUnk50 = 0.35f;
    m_unk54 = 0;
}

TWaterMesh::TWaterMesh()
{
    m_unk38 = 0;
    m_unk3C = 0;
    m_oUnk40 = TVector3::VEC_ZERO;
}

TWaterMesh::~TWaterMesh()
{
}

TWaterMaterial::TWaterMaterial()
{
}

} // namespace Toshi
