// TSysShaderHAL: the shaders on the device (calls EnableHighEnd out of line).
#define TSYSSHADERD3D_EXPORTS
#include "TSysShaderD3D.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TRenderD3DInterface.h"
#include "TRegMaterial.h"
#include "TRenderPacket.h"
#include "TRenderContext.h"

namespace Toshi {

// The byte code of the shaders
extern const unsigned long g_10009120[];        // vertex shader
extern const unsigned long g_10009260[];        // vertex shader with light scattering
extern const unsigned long g_10009780[];        // pixel shader with light scattering

bool TSysShaderHAL::Validate()
{
    if (!IsValid())
    {
        EnableHighEnd(true);
        IDirect3DDevice8* device = static_cast<TRenderD3DInterface*>(m_pRenderer)->GetD3DDevice();
        if (device == 0)
        {
            return false;
        }
        if (!m_bHighEnd)
        {
            m_dwVertexShader = 0x142;           // D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1
        }
        else
        {
            TRenderD3DInterface::TD3DAssert(device->CreateVertexShader(SHADERDECL, g_10009120, &m_dwVertexShader, 0), "Failure to create the vertex shader!");
        }
        if (m_bLightScattering == true)
        {
            long result = device->CreateVertexShader(SHADERDECL, g_10009260, &m_dwScatteringVertexShader, 0);
            TRenderD3DInterface::TD3DAssert(result, "Failure to create the light scattering vertex shader!");
            if (result < 0)
            {
                m_dwScatteringVertexShader = 0xFFFFFFFF;
                m_bLightScattering = false;
            }
            result = device->CreatePixelShader(g_10009780, &m_dwScatteringPixelShader);
            TRenderD3DInterface::TD3DAssert(result, "Failure to create the light scattering pixel shader!");
            if (result < 0)
            {
                m_dwScatteringPixelShader = 0xFFFFFFFF;
                m_bLightScattering = false;
            }
        }
        return TResource::Validate();
    }
    return true;
}

bool TSysMeshHAL::Render()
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
