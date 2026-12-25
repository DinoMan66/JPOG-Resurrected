// TTerrainInterface: the texture matrices of the terrain materials.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"

namespace Toshi {

void TTerrainInterface::SetUVMatrix(TMatrix44* pMatrix, int index)
{
    m_aoUVMatrices[index] = *pMatrix;
}

void TTerrainInterface::GetUVMatrix(TMatrix44* pMatrix, int index)
{
    *pMatrix = m_aoUVMatrices[index];
}

} // namespace Toshi
