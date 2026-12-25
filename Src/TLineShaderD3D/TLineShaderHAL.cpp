// Line shader, Direct3D version.
#include "TLineShaderD3D.h"
#include "TNewDelete.h"

namespace Toshi {

TLineShaderHAL::TLineShaderHAL()
{
}

bool TLineShaderHAL::Create()
{
    return TLineShader::Create();
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TLineMaterialHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TLineMeshHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TLineShaderHAL)

TLineShaderHAL* TLineMaterialHAL::GetShader()
{
    return static_cast<TLineShaderHAL*>(m_pShader);
}

TLineMaterialHAL* TLineMeshHAL::GetMaterial()
{
    return static_cast<TLineMaterialHAL*>(m_pMaterial);
}

TLineMesh* TLineShaderHAL::CreateMesh(const char*)
{
    return 0;
}

TLineMaterial* TLineShaderHAL::CreateMaterial(const char*)
{
    return 0;
}

void TLineShaderHAL::OnDestroy()
{
    TResource::OnDestroy();
}

void TLineShaderHAL::Render(TRenderPacket*)
{
}

void TLineShaderHAL::Invalidate()
{
}

bool TLineShaderHAL::Validate()
{
    return true;
}


} // namespace Toshi
