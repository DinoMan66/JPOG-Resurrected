// TSkinShaderHAL::Flush: drawing the skinned meshes that wait in the order table.
#include "TSkinShaderD3D.h"
#include "TRenderContext.h"
#include "TRenderD3DInterface.h"

namespace Toshi {

// names: guess
static DWORD s_dwLowEndFog = 1;
static DWORD s_dwHighEndFog = 1;

// name: guess; TGrassShaderHAL::Flush works the colour out in the same way
static inline DWORD GetFogColour(const TVector4& colour)
{
    return 0xFF000000 | ((unsigned int)(colour.x * 255.0f) << 16) | ((unsigned int)(colour.y * 255.0f) << 8) |
           (unsigned int)(colour.z * 255.0f);
}

void TSkinShaderHAL::Flush()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    TRenderContext* context = GetRenderer()->GetCurrentRenderContext();
    HRESULT result;
    if (IsHighEndSkinning()) {
        if (!m_bLightScattering) {
            result = GetRenderer()->GetD3DDevice()->SetVertexShader(GetVertexShaderHandle());
            // The vertex shader works out the fog; the fixed pipeline only gets the colour
            float fogStart = context->m_fFogDistanceStart;
            float fogEnd = context->m_fFogDistanceEnd;
            DWORD fogColour = GetFogColour(context->m_oFogColour);
            device->SetRenderState(D3DRS_FOGENABLE, s_dwHighEndFog);
            device->SetRenderState(D3DRS_FOGCOLOR, fogColour);
            device->SetRenderState(D3DRS_FOGVERTEXMODE, 3);
            device->SetRenderState(D3DRS_FOGTABLEMODE, 0);
            device->SetRenderState(D3DRS_RANGEFOGENABLE, 0);
            float start = 1.0f;
            float end = 0.0f;
            device->SetRenderState(D3DRS_FOGSTART, *reinterpret_cast<DWORD*>(&start));
            device->SetRenderState(D3DRS_FOGEND, *reinterpret_cast<DWORD*>(&end));
            TVector4 white(1.0f, 1.0f, 1.0f, 0.0f);
            TVector4 black(0.0f, 0.0f, 0.0f, 0.0f);
            device->SetVertexShaderConstant(0x5D, &black, 1);
            device->SetVertexShaderConstant(0x5E, &white, 1);
            TVector4 fog;
            fog.z = 1.0f;
            fog.w = 0.0f;
            fog.x = fogStart;
            fog.y = 1.0f / (fogEnd - fogStart);
            device->SetVertexShaderConstant(0x5C, &fog, 1);
        } else {
            result = GetRenderer()->GetD3DDevice()->SetVertexShader(m_unk64);
        }
    } else {
        result = GetRenderer()->GetD3DDevice()->SetVertexShader(0x1D2);
        device->SetRenderState(D3DRS_LIGHTING, 1);
        float fogStart = context->m_fFogDistanceStart;
        float fogEnd = context->m_fFogDistanceEnd;
        DWORD fogColour = GetFogColour(context->m_oFogColour);
        device->SetRenderState(D3DRS_FOGENABLE, s_dwLowEndFog);
        device->SetRenderState(D3DRS_FOGCOLOR, fogColour);
        device->SetRenderState(D3DRS_FOGVERTEXMODE, 3);
        device->SetRenderState(D3DRS_FOGSTART, *reinterpret_cast<DWORD*>(&fogStart));
        device->SetRenderState(D3DRS_FOGEND, *reinterpret_cast<DWORD*>(&fogEnd));
    }
    TRenderD3DInterface::TD3DAssert(result, 0);

    if (m_bRenderEnvMap == true) {
        if (!m_bLightScattering) {
            if (m_dwPixelShader == 0xFFFFFFFF) {
                return;
            }
            GetRenderer()->GetD3DDevice()->SetPixelShader(m_dwPixelShader);
        } else {
            if (m_unk60 == 0xFFFFFFFF) {
                return;
            }
            GetRenderer()->GetD3DDevice()->SetPixelShader(m_unk60);
        }
    } else {
        if (!m_bLightScattering) {
            GetRenderer()->GetD3DDevice()->SetPixelShader(0);
        } else {
            GetRenderer()->GetD3DDevice()->SetPixelShader(m_unk5C);
        }
    }

    device->SetRenderState(D3DRS_ALPHATESTENABLE, 1);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
    device->SetRenderState(D3DRS_SRCBLEND, 5);
    device->SetRenderState(D3DRS_DESTBLEND, 6);
    device->SetRenderState(D3DRS_ALPHAFUNC, 5);
    DWORD specular;
    device->GetRenderState(D3DRS_SPECULARENABLE, &specular);
    device->SetRenderState(D3DRS_SPECULARENABLE, 0);
    device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_CURRENT);
    device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
    device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    if (m_bRenderEnvMap == true) {
        device->SetRenderState(D3DRS_CULLMODE, 3);          // the picture in the environment map is a mirror image
    } else {
        device->SetRenderState(D3DRS_CULLMODE, 2);
    }
    m_oOrderTable.Render();
    device->SetRenderState(D3DRS_SPECULARENABLE, specular);
    device->SetRenderState(D3DRS_FOGENABLE, 0);
    TRenderD3DInterface::TD3DAssert(GetRenderer()->GetD3DDevice()->SetPixelShader(0), 0);
}

} // namespace Toshi
