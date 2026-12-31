// TSkinShaderHAL::Validate.
#define TSKINSHADERD3D_EXPORTS
#include "TSkinShaderD3D.h"
#include "TRenderAdapter.h"
#include "TRenderD3DInterface.h"
#include "TTextureResourceHAL.h"

namespace Toshi {

// the byte code of the shaders
extern const unsigned long g_1000d220[];
extern const unsigned long g_1000d7e0[];
extern const unsigned long g_1000d960[];
extern const unsigned long g_1000d880[];
extern const unsigned long g_1000de00[];

bool TSkinShaderHAL::Validate()
{
    if (!IsValid())
    {
        EnableHighEndSkinning(true);
        m_dwVertexShader = 0xFFFFFFFF;
        m_dwPixelShader = 0xFFFFFFFF;
        m_unk5C = 0xFFFFFFFF;
        m_unk60 = 0xFFFFFFFF;
        TRenderD3DInterface* renderer = static_cast<TRenderD3DInterface*>(m_pRenderer);
        if (IsHighEndSkinning())
        {
            IDirect3DDevice8* device = renderer->GetD3DDevice();
            HRESULT result = device->CreateVertexShader(SHADERDECL, g_1000d220, &m_dwVertexShader, renderer->GetCurrentDevice()->SupportsHardwareTransfomations() == true ? 0 : D3DUSAGE_SOFTWAREPROCESSING);
            TRenderD3DInterface::TD3DAssert(result, "Failure to create the vertex shader!");
            if (FAILED(result))
            {
                return false;
            }
        }
        if (IsLightScattering())
        {
            if (FAILED(renderer->GetD3DDevice()->CreatePixelShader(g_1000d7e0, &m_dwPixelShader)))
            {
                m_dwPixelShader = 0xFFFFFFFF;
            }
            IDirect3DDevice8* device = renderer->GetD3DDevice();
            HRESULT result = device->CreateVertexShader(SHADERDECL, g_1000d960, &m_unk64, renderer->GetCurrentDevice()->SupportsHardwareTransfomations() == true ? 0 : D3DUSAGE_SOFTWAREPROCESSING);
            TRenderD3DInterface::TD3DAssert(result, "Failure to create the vertex shader!");
            if (FAILED(result))
            {
                return false;
            }
            if (FAILED(renderer->GetD3DDevice()->CreatePixelShader(g_1000d880, &m_unk5C)))
            {
                m_unk5C = 0xFFFFFFFF;
            }
            if (FAILED(renderer->GetD3DDevice()->CreatePixelShader(g_1000de00, &m_unk60)))
            {
                m_unk60 = 0xFFFFFFFF;
            }
        }
        GetBlendMinMax();
        CheckForSSE();
        CheckForSSE2();
        return TResource::Validate();
    }
    return true;
}

} // namespace Toshi
