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

} // namespace Toshi
