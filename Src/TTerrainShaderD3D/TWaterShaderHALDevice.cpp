// TWaterShaderHAL: the water is drawn by the terrain shader.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TNewDelete.h"
#include "TTerrainInterface.h"

namespace Toshi {

bool TWaterShaderHAL::Validate()
{
    if (!IsValid()) {
        return TResource::Validate();
    }
    return true;
}

void TWaterShaderHAL::Invalidate()
{
    if (IsValid() == true) {
        TWaterShaderHAL::Invalidate();
    }
}

bool TWaterShaderHAL::Create(TTerrainInterface* terrain)
{
    m_pTerrain = terrain;
    return TWaterShader::Create(terrain);
}

void TWaterShaderHAL::Flush()
{
    if (m_pTerrain != 0) {
        static_cast<TTerrainShaderHAL*>(m_pTerrain->GetTerrainShader())->RenderWater();
    }
}

} // namespace Toshi
