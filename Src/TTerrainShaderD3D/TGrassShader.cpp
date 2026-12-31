// The platform independent grass mesh and material (0x11760-0x11910): the bases of TGrassMeshHAL
// and TGrassMaterialHAL.
// Their other virtual functions are not written yet.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"

namespace Toshi {

TGrassMesh::TGrassMesh()
{
    m_unk38 = 0;
    m_unk3C = 0;
    m_oUnk40 = TVector3::VEC_ZERO;
}

TGrassMesh::~TGrassMesh()
{
}

TGrassMaterial::TGrassMaterial()
{
}

TTerrainInterface* TGrassShader::f100119a0()
{
    return m_pTerrain;
}

bool TGrassMesh::Create(unsigned int type, const TVector3& position)
{
    if (IsCreated() == true)
    {
        return true;
    }
    m_unk38 = 0;
    m_unk3C = type;
    m_oUnk40 = position;
    if (!Allocate())
    {
        return false;
    }
    return TMesh::Create();
}

bool TGrassShader::f100119b0(TTerrainInterface* terrain)
{
    return TShader::Create();
}

} // namespace Toshi
