// System shader, Direct3D version: class functions and accessors.
#include "TSysShaderD3D.h"
#include "TNewDelete.h"

namespace Toshi {

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSysMaterialHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSysMeshHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSysShaderHAL)

TSysShaderHAL* TSysMaterialHAL::GetShader()
{
    return static_cast<TSysShaderHAL*>(m_pShader);
}

TRenderD3DInterface* TSysMaterialHAL::GetRenderer() const
{
    return (TRenderD3DInterface*)m_pRenderer;
}

unsigned long TSysMeshHAL::GetZBias()
{
    return m_ulZBias;
}

void TSysMeshHAL::SetZBias(int zBias)
{
    m_ulZBias = zBias;
}

TSysMaterialHAL* TSysMeshHAL::GetMaterial()
{
    return static_cast<TSysMaterialHAL*>(m_pMaterial);
}

TSysShaderHAL* TSysMeshHAL::GetShader()
{
    return static_cast<TSysShaderHAL*>(m_pShader);
}

bool TSysShaderHAL::OnResetDevice()
{
    Validate();
    return true;
}

bool TSysShaderHAL::OnLostDevice()
{
    Invalidate();
    return true;
}

unsigned long TSysShaderHAL::GetVertexShaderHandle()
{
    Validate();
    return m_dwVertexShader;
}

void TSysShaderHAL::OnDestroy()
{
    TResource::OnDestroy();
}

bool TSysShaderHAL::IsLightScattering()
{
    return m_bLightScattering;
}

TOrderTable* TSysShaderHAL::GetOrderTable()
{
    return &m_oOrderTable;
}


} // namespace Toshi
