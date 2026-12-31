// TTerrainMaterialHAL::PreRender: the states of the device and the constants of the vertex shader for the terrain.
// The original also has a local of 0.66 (a fog density) and a static vector of 0.8 that it never uses; they are left out here.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TMath.h"
#include "TRenderContextD3D.h"
#include "TRenderD3DInterface.h"
#include "d3dx8min.h"

namespace Toshi {

extern bool g_1004af14;                 // set once terrain has been drawn; without it there is no water (TTerrainShaderHAL::RenderWater)
extern unsigned int g_10042298;         // whether the simple terrain has fog
extern float g_1004229c;                // the scale of the light that the air scatters.  what it is: guess
extern float g_100422a0;                // the direction in which haze scatters (the g of Henyey and Greenstein)
extern D3DXMATRIX g_1014c3a0;           // from the model to the screen

void TTerrainMaterialHAL::PreRender()
{
    IDirect3DDevice8* device = static_cast<TRenderD3DInterface*>(m_pRenderer)->GetD3DDevice();
    TRenderContextD3D* context = static_cast<TRenderContextD3D*>(m_pRenderer->GetCurrentRenderContext());
    device->SetRenderState(D3DRS_ALPHAFUNC, 8);
    device->SetRenderState(D3DRS_LIGHTING, 1);
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(141), 1);
    device->SetRenderState(D3DRS_SPECULARENABLE, 1);
    unsigned int fogColour = static_cast<TTerrainShaderHAL*>(m_pShader)->CalcFogColour();
    if (!static_cast<TTerrainShaderHAL*>(m_pShader)->IsHighEndTerrain()) {
        static TMatrix44 s_oIdentity = TMatrix44::IDENTITY;
        device->SetTransform(D3DTS_VIEW, reinterpret_cast<const D3DMATRIX*>(&s_oIdentity));
        device->SetTransform(D3DTS_PROJECTION, reinterpret_cast<const D3DMATRIX*>(&context->GetViewProjectionMatrix()));
        device->SetTransform(D3DTS_WORLD, reinterpret_cast<const D3DMATRIX*>(&context->m_oModelViewMatrix));
        device->SetTextureStageState(0, D3DTSS_ADDRESSU, 1);
        device->SetTextureStageState(0, D3DTSS_ADDRESSV, 1);
        device->SetTextureStageState(0, D3DTSS_MINFILTER, 2);
        device->SetTextureStageState(0, D3DTSS_MAGFILTER, 2);
        if (static_cast<TTerrainShaderHAL*>(m_pShader)->IsTerrainDetailPass()) {
            device->SetTextureStageState(1, D3DTSS_MINFILTER, 2);
            device->SetTextureStageState(1, D3DTSS_MAGFILTER, 2);
            device->SetTextureStageState(1, D3DTSS_MIPFILTER, 2);
            device->SetTextureStageState(1, D3DTSS_ADDRESSU, 1);
            device->SetTextureStageState(1, D3DTSS_ADDRESSV, 1);
            device->SetRenderState(D3DRS_LIGHTING, 0);
        }
        device->SetRenderState(D3DRS_LIGHTING, 0);
        device->SetRenderState(D3DRS_FOGENABLE, g_10042298);
        device->SetRenderState(D3DRS_FOGCOLOR, fogColour);
        device->SetRenderState(D3DRS_FOGVERTEXMODE, 3);
        float fogStart = context->m_fFogDistanceStart;
        float fogEnd = context->m_fFogDistanceEnd;
        device->SetRenderState(D3DRS_FOGSTART, *reinterpret_cast<DWORD*>(&fogStart));
        device->SetRenderState(D3DRS_FOGEND, *reinterpret_cast<DWORD*>(&fogEnd));
    } else {
        bool mipmapping = static_cast<TTerrainShaderHAL*>(m_pShader)->IsVolumeTextureMipping();
        device->SetTextureStageState(0, D3DTSS_MINFILTER, 2);
        device->SetTextureStageState(0, D3DTSS_MAGFILTER, 2);
        device->SetTextureStageState(0, D3DTSS_MIPFILTER, mipmapping ? 2 : 0);
        device->SetTextureStageState(1, D3DTSS_MINFILTER, 2);
        device->SetTextureStageState(1, D3DTSS_MAGFILTER, 2);
        device->SetTextureStageState(1, D3DTSS_MIPFILTER, mipmapping ? 2 : 0);
        device->SetTextureStageState(2, D3DTSS_MINFILTER, 2);
        device->SetTextureStageState(2, D3DTSS_MAGFILTER, 2);
        device->SetTextureStageState(2, D3DTSS_MIPFILTER, mipmapping ? 2 : 0);
        device->SetTextureStageState(3, D3DTSS_MINFILTER, 2);
        device->SetTextureStageState(3, D3DTSS_MAGFILTER, 2);
        device->SetTextureStageState(3, D3DTSS_MIPFILTER, mipmapping ? 2 : 0);
        device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(25), 3);
        device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(25), 3);
        device->SetTextureStageState(2, static_cast<D3DTEXTURESTAGESTATETYPE>(25), 3);
        device->SetTextureStageState(3, static_cast<D3DTEXTURESTAGESTATETYPE>(25), 3);
        device->SetTextureStageState(0, D3DTSS_ADDRESSU, 1);
        device->SetTextureStageState(1, D3DTSS_ADDRESSU, 1);
        device->SetTextureStageState(2, D3DTSS_ADDRESSU, 1);
        device->SetTextureStageState(3, D3DTSS_ADDRESSU, 1);
        device->SetTextureStageState(0, D3DTSS_ADDRESSV, 1);
        device->SetTextureStageState(1, D3DTSS_ADDRESSV, 1);
        device->SetTextureStageState(2, D3DTSS_ADDRESSV, 1);
        device->SetTextureStageState(3, D3DTSS_ADDRESSV, 1);
        device->SetRenderState(D3DRS_LIGHTING, 1);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(141), 1);
        device->SetRenderState(D3DRS_SPECULARENABLE, 1);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
        device->SetRenderState(D3DRS_SRCBLEND, 5);
        device->SetRenderState(D3DRS_DESTBLEND, 6);
        device->SetRenderState(D3DRS_FOGENABLE, 0);
        device->SetRenderState(D3DRS_FOGCOLOR, fogColour);
        device->SetRenderState(D3DRS_FOGTABLEMODE, 3);
        float fogStart = context->m_fFogDistanceStart;
        float fogEnd = context->m_fFogDistanceEnd;
        device->SetRenderState(D3DRS_FOGSTART, *reinterpret_cast<DWORD*>(&fogStart));
        device->SetRenderState(D3DRS_FOGEND, *reinterpret_cast<DWORD*>(&fogEnd));

        D3DXMATRIX modelViewProjection;
        D3DXMatrixMultiply(&modelViewProjection, reinterpret_cast<const D3DXMATRIX*>(&context->m_oModelViewMatrix),
                           reinterpret_cast<const D3DXMATRIX*>(&context->GetViewProjectionMatrix()));
        D3DXMatrixTranspose(&modelViewProjection, &modelViewProjection);
        g_1014c3a0 = modelViewProjection;
        TRenderD3DInterface::TD3DAssert(device->SetVertexShaderConstant(0, &modelViewProjection, 4),
                                        "Failure to set matrix constant for terrain vertex shader!\n");

        // The air: how much light its molecules and its haze scatter
        static TVector3 s_oBetaRayleigh(0.003f, 0.003f, 0.003f);
        static TVector3 s_oBetaMie(0.015f, 0.01f, 0.01f);
        static TVector3 s_oReflectance(0.0138f, 0.0113f, 0.08f);
        TMatrix44 worldToModel = context->m_oModelViewMatrix;
        TMatrix44 modelView = context->m_oModelViewMatrix;
        D3DXMatrixTranspose(reinterpret_cast<D3DXMATRIX*>(&modelView), reinterpret_cast<D3DXMATRIX*>(&modelView));
        device->SetVertexShaderConstant(0x11, &modelView, 4);
        worldToModel.Invert();
        device->SetVertexShaderConstant(0x15, &worldToModel.AsBasisVector4(3), 1);
        static TVector4 s_oSunDirection(1.0f, 1.0f, 1.0f, 0.0f);
        s_oSunDirection.Normalise();
        TVector4 constants(1.0f, 1.0f / TMath::Log(2.0f), 0.0f, 0.2f);
        device->SetVertexShaderConstant(0x17, &constants, 1);
        TVector4 beta(s_oBetaRayleigh.x + s_oBetaMie.x, s_oBetaRayleigh.y + s_oBetaMie.y, s_oBetaRayleigh.z + s_oBetaMie.z, 1.0f);
        TVector4 oneOverBeta(1.0f / beta.x, 1.0f / beta.y, 1.0f / beta.z, 1.0f);
        device->SetVertexShaderConstant(0x18, &beta, 1);
        device->SetVertexShaderConstant(0x1D, &oneOverBeta, 1);
        TVector4 reflectance(s_oReflectance.x, s_oReflectance.y, s_oReflectance.z, 1.0f);
        device->SetVertexShaderConstant(0x19, &reflectance, 1);
        TVector4 phase(1.0f - g_100422a0 * g_100422a0, 1.0f + g_100422a0, g_100422a0 + g_100422a0, 1.0f);
        device->SetVertexShaderConstant(0x1A, &phase, 1);
        TVector4 scale(1.0f, g_1004229c, 1.0f, 1.0f);
        device->SetVertexShaderConstant(0x1E, &scale, 1);
        float rayleighScale = 3.0f / (16.0f * TMath::PI);
        TVector4 rayleigh(s_oBetaRayleigh.x * rayleighScale, s_oBetaRayleigh.y * rayleighScale, s_oBetaRayleigh.z * rayleighScale, 1.0f);
        device->SetVertexShaderConstant(0x1B, &rayleigh, 1);
        float mieScale = 1.0f / (4.0f * TMath::PI);
        TVector4 mie(s_oBetaMie.x * mieScale, s_oBetaMie.y * mieScale, s_oBetaMie.z * mieScale, 1.0f);
        device->SetVertexShaderConstant(0x1C, &mie, 1);
        TVector4 unk(1.0f, -0.4f, 1.0f, 0.0f);
        device->SetVertexShaderConstant(0x20, &unk, 1);
        static_cast<TTerrainShaderHAL*>(m_pShader)->SetTerrainScatteringConstants(device, false);
    }
    g_1004af14 = true;
}

} // namespace Toshi
