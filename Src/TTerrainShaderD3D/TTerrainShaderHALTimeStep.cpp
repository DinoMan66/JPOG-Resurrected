// TTerrainShaderHAL::DoSingleTimeStep_Optimized: one step of the water simulation, worked out by pixel shaders on small
// textures that hold the height and the speed of the water.
#define TTERRAINSHADERD3D_EXPORTS
#include <stdlib.h>
#include "TTerrainShaderD3D.h"
#include "TKernelInterface.h"
#include "TMath.h"
#include "TRenderD3DInterface.h"
#include "TScheduler.h"

namespace Toshi {

extern float g_10042294;            // the length of the previous frame

void TTerrainShaderHAL::DoSingleTimeStep_Optimized()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    device->SetVertexShader(m_unk35C);
    SetOffsets_ZeroOffsets();
    GetRenderer()->GetD3DDevice()->SetStreamSource(0, m_pNormalMapQuad, 20);
    GetRenderer()->GetD3DDevice()->SetVertexShaderConstant(0x1D, &m_unk3B4, 1);

    // The first time the textures are made empty; after that, source and target change places
    if (m_unk344 == 0) {
        m_unk34C = 0;
        m_unk340 = m_apEnvMapTextures[m_unk34C];
        m_unk358 = 1;
        m_unk348 = 2;
        m_unk350 = 3;
        device->SetRenderTarget(m_apEnvMapSurfaces[m_unk348], 0);
        device->Clear(0, 0, D3DCLEAR_TARGET, 0x80808080, 1.0f, 0);
        device->SetRenderTarget(m_apEnvMapSurfaces[m_unk34C], 0);
        device->Clear(0, 0, D3DCLEAR_TARGET, 0x80808080, 1.0f, 0);
    } else if (m_unk344 == 1) {
        int target = m_unk348;
        m_unk348 = m_unk34C;
        m_unk34C = target;
        m_unk340 = m_apEnvMapTextures[m_unk34C];
        m_unk358 = 1;
        m_unk350 = 3;
    }

    TVector4 up(0.0f, 1.0f, 0.0f, 0.0f);
    device->SetVertexShaderConstant(2, m_afUnk3C4, 4);
    device->SetVertexShaderConstant(0x1F, &up, 1);
    TVector4 factor(m_unk38C, m_unk38C, m_unk38C, m_unk38C);
    device->SetPixelShader(m_unk360);
    device->SetPixelShaderConstant(2, &factor, 1);
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(8), 3);          // FILLMODE
    int address = m_unk3B1 ? 1 : 3;                                         // repeats, or stops at the edge
    for (int i = 0; i < 4; i++) {
        device->SetTextureStageState(i, D3DTSS_ADDRESSU, address);
        device->SetTextureStageState(i, D3DTSS_ADDRESSV, address);
        device->SetTextureStageState(i, D3DTSS_MAGFILTER, 2);
        device->SetTextureStageState(i, D3DTSS_MINFILTER, 2);
        device->SetTextureStageState(i, D3DTSS_MIPFILTER, 0);
    }

    // How far the step goes depends on the mean length of the last two frames
    static float s_fSpeed = m_unk378 * 30.0f;
    static float s_fHeight = m_unk37C * 30.0f;
    TScheduler* scheduler = GetRenderer()->GetKernelInterface()->GetScheduler();
    float delta = (g_10042294 + scheduler->GetCurrentTimeDelta()) * 0.5f;
    g_10042294 = scheduler->GetCurrentTimeDelta();
    float speed = TMath::Min(0.65f, delta * s_fSpeed);
    float height = TMath::Min(0.65f, delta * s_fHeight);
    TVector4 speedFactor(0.0f, speed, 0.0f, 0.0f);
    TVector4 heightFactor(0.0f, 0.0f, height, height);
    device->SetPixelShaderConstant(0, &speedFactor, 1);
    device->SetPixelShaderConstant(1, &heightFactor, 1);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
    CreateUVBlurOffsets();
    device->SetTexture(0, 0);
    device->SetTexture(1, 0);
    device->SetTexture(2, 0);
    device->SetTexture(3, 0);
    m_unk340 = m_apEnvMapTextures[m_unk34C];
    device->SetRenderTarget(m_apEnvMapSurfaces[m_unk348], 0);
    device->SetTexture(0, m_unk340);
    device->SetTexture(1, m_unk340);
    device->SetTexture(2, m_unk340);
    device->SetTexture(3, m_unk340);
    SetOffsets_Blur();
    device->DrawPrimitive(6, 0, 2);                                         // TRIANGLEFAN
    int target = m_unk348;
    m_unk348 = m_unk34C;
    m_unk34C = target;
    m_unk340 = m_apEnvMapTextures[m_unk34C];

    // Now and then something falls into the water. The picture repeats, so what lies over an edge is drawn at the other one too
    float random = rand() * (1.0f / RAND_MAX);
    if (m_fDropletFreq > random) {
        float size = m_fDropletMinSize + rand() * (1.0f / RAND_MAX) * (m_fDropletMaxSize - m_fDropletMinSize);
        float x = rand() * (1.0f / RAND_MAX);
        float y = rand() * (1.0f / RAND_MAX);
        AddDroplet(x, y, size);
        if (x < size * 0.5f) {
            AddDroplet(x + 1.0f, y, size);
            if (y < size * 0.5f) {
                AddDroplet(x, y + 1.0f, size);
                AddDroplet(x + 1.0f, y + 1.0f, size);
            } else if (y > 1.0f - size * 0.5f) {
                AddDroplet(x, y - 1.0f, size);
                AddDroplet(x + 1.0f, y - 1.0f, size);
            }
        } else if (x > 1.0f - size * 0.5f) {
            AddDroplet(x - 1.0f, y, size);
            if (y < size * 0.5f) {
                AddDroplet(x, y + 1.0f, size);
                AddDroplet(x - 1.0f, y + 1.0f, size);
            } else if (y > 1.0f - size * 0.5f) {
                AddDroplet(x, y - 1.0f, size);
                AddDroplet(x - 1.0f, y - 1.0f, size);
            }
        } else if (y < size * 0.5f) {
            AddDroplet(x, y + 1.0f, size);
        } else if (y > 1.0f - size * 0.5f) {
            AddDroplet(x, y - 1.0f, size);
        }
    }
    if (m_unk3A4 > random) {
        float size = m_unk3A8 + rand() * (1.0f / RAND_MAX) * (m_unk3AC - m_unk3A8);
        float x = rand() * (1.0f / RAND_MAX);
        float y = rand() * (1.0f / RAND_MAX);
        AddNoise(x, y, size);
        if (x < size * 0.5f) {
            AddNoise(x + 1.0f, y, size);
            if (y < size * 0.5f) {
                AddNoise(x, y + 1.0f, size);
                AddNoise(x + 1.0f, y + 1.0f, size);
            } else if (y > 1.0f - size * 0.5f) {
                AddNoise(x, y - 1.0f, size);
                AddNoise(x + 1.0f, y - 1.0f, size);
            }
        } else if (x > 1.0f - size * 0.5f) {
            AddNoise(x - 1.0f, y, size);
            if (y < size * 0.5f) {
                AddNoise(x, y + 1.0f, size);
                AddNoise(x - 1.0f, y + 1.0f, size);
            } else if (y > 1.0f - size * 0.5f) {
                AddNoise(x, y - 1.0f, size);
                AddNoise(x - 1.0f, y - 1.0f, size);
            }
        } else if (y < size * 0.5f) {
            AddNoise(x, y + 1.0f, size);
        } else if (y > 1.0f - size * 0.5f) {
            AddNoise(x, y - 1.0f, size);
        }
    }
    DrawDroplets();
    DrawNoise();

    // The forces between the neighbours, then the new heights
    GetRenderer()->GetD3DDevice()->SetVertexShaderConstant(0x1D, &m_unk3B4, 1);
    device->SetVertexShaderConstant(2, m_afUnk3C4, 4);
    device->SetVertexShaderConstant(0x1F, &up, 1);
    device->SetRenderTarget(m_apEnvMapSurfaces[m_unk358], 0);
    device->SetPixelShader(m_unk368);
    device->SetPixelShaderConstant(2, &factor, 1);
    SetOffsets_Step1();
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
    device->SetRenderState(D3DRS_SRCBLEND, 2);
    device->SetRenderState(D3DRS_DESTBLEND, 1);
    device->SetTexture(0, m_unk340);
    device->SetTexture(1, m_unk340);
    device->SetTexture(2, m_unk340);
    device->SetTexture(3, m_unk340);
    device->DrawPrimitive(6, 0, 2);

    device->SetRenderTarget(m_apEnvMapSurfaces[m_unk348], 0);
    device->SetPixelShader(m_unk36C);
    SetOffsets_Step2();
    factor.Set(0.0f, 0.0f, m_unk388, m_unk388);
    device->SetPixelShaderConstant(0, &speedFactor, 1);
    device->SetPixelShaderConstant(1, &heightFactor, 1);
    device->SetPixelShaderConstant(4, &factor, 1);
    device->SetTexture(0, m_apEnvMapTextures[m_unk358]);
    device->SetTexture(1, m_unk340);
    device->SetTexture(2, 0);
    device->SetTexture(3, 0);
    device->SetPixelShaderConstant(0, &speedFactor, 1);
    device->SetPixelShaderConstant(1, &heightFactor, 1);
    device->DrawPrimitive(6, 0, 2);
    GenerateNormalMap();
    if (m_unk344 == 0) {
        m_unk344 = 1;
    } else if (m_unk344 == 1) {
        m_unk344 = 1;
    }
    device->SetRenderTarget(m_pRenderTarget, m_pDepthStencilSurface);
}

} // namespace Toshi
