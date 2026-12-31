// TTerrainShaderHAL: rendering into the environment map and the normal map of the water.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"

namespace Toshi {

extern bool g_1004af10;         // everything is drawn into the environment map

// While enabled, everything is drawn into the environment map instead of the screen
void TTerrainShaderHAL::EnableRenderEnvMap(bool enable)
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    g_1004af10 = enable;
    if (IsHighEndWater()) {
        if (enable) {
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(22), 3);     // CULLMODE: the picture is mirrored
            device->SetRenderTarget(m_apEnvMapSurfaces[m_unk354], m_unk334);
            device->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xFF7287A0, 1.0f, 0);
            device->SetPixelShader(0);
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(27), 1);     // ALPHABLENDENABLE
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(19), 2);     // SRCBLEND
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(20), 1);     // DESTBLEND
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 2);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(2), 2);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(3), 3);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(4), 2);
            device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 1);
            device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(4), 1);
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(28), 0);     // FOGENABLE
        } else {
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(22), 2);     // CULLMODE
            device->SetRenderTarget(m_pRenderTarget, m_pDepthStencilSurface);
            device->SetPixelShader(0);
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(27), 1);     // ALPHABLENDENABLE
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(19), 2);     // SRCBLEND
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(20), 1);     // DESTBLEND
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 2);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(2), 2);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(3), 3);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(4), 2);
            device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 1);
            device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(4), 1);
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(28), 0);     // FOGENABLE
        }
    }
}

// The slopes come from the differences of the four neighbours in the height texture
void TTerrainShaderHAL::GenerateNormalMap()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    device->SetVertexShaderConstant(2, m_afUnk3C4, 4);
    device->SetRenderTarget(m_apEnvMapSurfaces[m_unk350], 0);
    device->SetTexture(0, m_apEnvMapTextures[m_unk348]);
    device->SetTexture(1, m_apEnvMapTextures[m_unk348]);
    device->SetTexture(2, m_apEnvMapTextures[m_unk348]);
    device->SetTexture(3, m_apEnvMapTextures[m_unk348]);
    device->SetPixelShader(m_unk364);
    float slopeX[4] = { m_unk384, 0.0f, 0.0f, 0.0f };
    float white[4] = { 1.0f, 1.0f, 0.0f, 0.0f };
    float half[4] = { 0.5f, 0.5f, 0.0f, 0.0f };
    float up[4] = { 0.0f, 0.0f, 1.0f, 0.0f };
    device->SetPixelShaderConstant(1, white, 1);
    device->SetPixelShaderConstant(2, half, 1);
    device->SetPixelShaderConstant(3, up, 1);
    device->SetPixelShaderConstant(5, slopeX, 1);
    slopeX[0] = 0.0f;
    slopeX[1] = m_unk384;
    device->SetPixelShaderConstant(6, slopeX, 1);
    SetOffsets_NearestNeighbors();
    device->DrawPrimitive(6, 0, 2);
}

} // namespace Toshi
