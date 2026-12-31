// TTerrainMeshHAL::Render: hands the mesh to its material with the current model view matrix.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TRegMaterial.h"
#include "TRenderPacket.h"
#include "TRenderContext.h"

namespace Toshi {

bool TTerrainMeshHAL::Render()
{
    if (!TMesh::Render())
    {
        return false;
    }
    TRenderContext* context = TResource::GetRenderer()->GetCurrentRenderContext();
    m_pMaterial->GetRegMaterial()->AddRenderPacket(this)->SetModelViewMatrix(context->GetModelViewMatrix());
    return true;
}

} // namespace Toshi
