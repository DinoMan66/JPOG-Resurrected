// TTerrainInterface's destructor. It calls Destroy out of line, so it has its own file.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TTerrainShader.h"
#include "TNewDelete.h"

namespace Toshi {

TTerrainInterface::~TTerrainInterface()
{
    ms_pTerrainInterface = 0;
    Destroy();
    delete[] m_pMeshCache;
    delete[] m_pGrassMeshCache;
    if (m_pWaterShader)
    {
        m_pWaterShader->vf15(0);
    }
    tfree(m_pHeightCache);
}

} // namespace Toshi
