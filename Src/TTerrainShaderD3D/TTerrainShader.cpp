// The platform independent terrain material and mesh (0x15a0-0x1850): the bases of
// TTerrainMaterialHAL and TTerrainMeshHAL. Their other virtual functions are not written yet.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"

namespace Toshi {

TTerrainMesh::TTerrainMesh()
{
    m_unk44 = 0;
    m_unk48 = 0;
    m_unk4C = 0;
    m_unk50 = 0;
    m_unk58 = 0;
    m_unk5C = 0;
}

TTerrainMesh::~TTerrainMesh()
{
}

TTerrainMaterial::TTerrainMaterial()
{
}

TTerrainMaterial::~TTerrainMaterial()
{
}

} // namespace Toshi
