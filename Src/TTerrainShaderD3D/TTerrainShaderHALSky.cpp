// TTerrainShaderHAL::RenderSky: the dome of the sky, with two cloud textures that blend into each other.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TMath.h"
#include "TRenderContextD3D.h"
#include "TRenderD3DInterface.h"
#include "d3dx8min.h"

namespace Toshi {

extern bool g_1004af10;             // everything is drawn into the environment map
extern float g_1004227c;            // the heights between which the sky fades out.  what they are: guess
extern float g_10042280;
extern TVector4 g_10042284;         // constant 0x5F of the vertex shader; y is -1 except in the environment map
extern TMatrix44 g_1014c200;        // from the view to the world
extern TMatrix44 g_1014c240;        // from the world to the view

void TTerrainShaderHAL::RenderSky()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    TRenderContextD3D* context = static_cast<TRenderContextD3D*>(GetRenderer()->GetCurrentRenderContext());
    g_1014c240 = context->m_oWorldViewMatrix;
    g_1014c200 = g_1014c240;
    g_1014c200.Invert();
    if (IsHighEndTerrain()) {
        device->SetRenderState(D3DRS_FOGENABLE, 0);
        device->SetStreamSource(0, m_pSkyVertexBuffer, 20);
        device->SetIndices(m_pSkyIndexBuffer, 0);
        device->SetVertexShader(m_unk78);
        device->SetPixelShader(m_unk88);

        TMatrix44 modelView = context->m_oModelViewMatrix;
        TMatrix44 projection = context->GetViewProjectionMatrix();
        D3DXMATRIX modelViewProjection;
        D3DXMatrixMultiply(&modelViewProjection, reinterpret_cast<D3DXMATRIX*>(&modelView), reinterpret_cast<D3DXMATRIX*>(&projection));
        D3DXMatrixTranspose(&modelViewProjection, &modelViewProjection);
        D3DXMATRIX worldView;
        D3DXMatrixTranspose(&worldView, reinterpret_cast<D3DXMATRIX*>(&g_1014c240));
        device->SetVertexShaderConstant(0x11, &worldView, 4);
        TVector4 eye(g_1014c200.m_f41, g_1014c200.m_f42, g_1014c200.m_f43, 0.0f);
        eye.y = 0.0f;
        device->SetVertexShaderConstant(0x15, &eye, 1);
        if (g_1004af10) {
            g_10042284.y = 0.0f;
        } else {
            g_10042284.y = -1.0f;
        }
        device->SetVertexShaderConstant(0x5F, &g_10042284, 1);
        SetTerrainScatteringConstants(device, true);
        device->SetRenderState(D3DRS_SPECULARENABLE, 0);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
        device->SetRenderState(D3DRS_SRCBLEND, 5);
        device->SetRenderState(D3DRS_DESTBLEND, 6);
        DWORD cullMode;
        device->GetRenderState(D3DRS_CULLMODE, &cullMode);
        device->SetRenderState(D3DRS_CULLMODE, 1);
        device->SetVertexShaderConstant(0, &modelViewProjection, 4);

        TMath::Clip(m_fSkyBlend, m_unk5BC, m_unk5C0);
        TVector4 blend(1.0f, 1.0f, 1.0f, m_fSkyBlend);
        device->SetPixelShaderConstant(1, &blend, 1);
        DWORD wrap0;
        DWORD wrap1;
        DWORD alphaTest;
        device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(128), &wrap0);
        device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(129), &wrap1);
        device->GetRenderState(D3DRS_ALPHATESTENABLE, &alphaTest);
        DWORD minFilter0;
        DWORD magFilter0;
        DWORD mipFilter0;
        DWORD addressU0;
        DWORD addressV0;
        DWORD minFilter1;
        DWORD magFilter1;
        DWORD mipFilter1;
        DWORD addressU1;
        DWORD addressV1;
        device->GetTextureStageState(0, D3DTSS_MINFILTER, &minFilter0);
        device->GetTextureStageState(0, D3DTSS_MAGFILTER, &magFilter0);
        device->GetTextureStageState(0, D3DTSS_MIPFILTER, &mipFilter0);
        device->GetTextureStageState(0, D3DTSS_ADDRESSU, &addressU0);
        device->GetTextureStageState(0, D3DTSS_ADDRESSV, &addressV0);
        device->GetTextureStageState(1, D3DTSS_MINFILTER, &minFilter1);
        device->GetTextureStageState(1, D3DTSS_MAGFILTER, &magFilter1);
        device->GetTextureStageState(1, D3DTSS_MIPFILTER, &mipFilter1);
        device->GetTextureStageState(1, D3DTSS_ADDRESSU, &addressU1);
        device->GetTextureStageState(1, D3DTSS_ADDRESSV, &addressV1);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, 0);

        if (m_apSkyTextures[m_iSkyBlendFrom] != 0) {
            device->SetTexture(0, m_apSkyTextures[m_iSkyBlendFrom]);
            device->SetTextureStageState(0, D3DTSS_ADDRESSU, 1);
            device->SetTextureStageState(0, D3DTSS_ADDRESSV, m_unk374);
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(128), 1);
            device->SetTextureStageState(0, D3DTSS_MINFILTER, 2);
            device->SetTextureStageState(0, D3DTSS_MAGFILTER, 2);
            device->SetTextureStageState(0, D3DTSS_MIPFILTER, 0);
        } else {
            device->SetTexture(0, 0);
        }
        if (m_apSkyTextures[m_iSkyBlendTo] != 0) {
            device->SetTexture(1, m_apSkyTextures[m_iSkyBlendTo]);
            device->SetTextureStageState(1, D3DTSS_ADDRESSU, 1);
            device->SetTextureStageState(1, D3DTSS_ADDRESSV, m_unk374);
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(129), 1);
            device->SetTextureStageState(1, D3DTSS_MINFILTER, 2);
            device->SetTextureStageState(1, D3DTSS_MAGFILTER, 2);
            device->SetTextureStageState(1, D3DTSS_MIPFILTER, 0);
        } else {
            device->SetTexture(1, 0);
        }
        // The sky fades out near the horizon
        static TVector4 s_oFade(g_10042280 * (1.0f / (g_10042280 - g_1004227c)), -(1.0f / (g_10042280 - g_1004227c)), 1.0f, 0.0f);
        device->SetVertexShaderConstant(0x23, &s_oFade, 1);
        device->DrawIndexedPrimitive(5, 0, m_unk55C, 0, m_unk560);

        device->SetRenderState(D3DRS_CULLMODE, cullMode);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, alphaTest);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(128), wrap0);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(129), wrap1);
        device->SetTextureStageState(0, D3DTSS_MINFILTER, minFilter0);
        device->SetTextureStageState(0, D3DTSS_MAGFILTER, magFilter0);
        device->SetTextureStageState(0, D3DTSS_MIPFILTER, mipFilter0);
        device->SetTextureStageState(0, D3DTSS_ADDRESSU, addressU0);
        device->SetTextureStageState(0, D3DTSS_ADDRESSV, addressV0);
        device->SetTextureStageState(1, D3DTSS_MINFILTER, minFilter1);
        device->SetTextureStageState(1, D3DTSS_MAGFILTER, magFilter1);
        device->SetTextureStageState(1, D3DTSS_MIPFILTER, mipFilter1);
        device->SetTextureStageState(1, D3DTSS_ADDRESSU, addressU1);
        device->SetTextureStageState(1, D3DTSS_ADDRESSV, addressV1);
    } else {
        IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
        TRenderContextD3D* context = static_cast<TRenderContextD3D*>(GetRenderer()->GetCurrentRenderContext());
        static TMatrix44 s_oIdentity = TMatrix44::IDENTITY;
        static unsigned int s_uiFogEnable = 0;

        // The dome stays at the place of the camera, but keeps its height
        TMatrix44 modelView = context->m_oModelViewMatrix;
        modelView.InvertOrthogonal();
        modelView.m_f41 = 0.0f;
        modelView.m_f43 = 0.0f;
        modelView.InvertOrthogonal();
        device->SetVertexShader(0x102);
        device->SetTransform(D3DTS_VIEW, reinterpret_cast<const D3DMATRIX*>(&s_oIdentity));
        device->SetTransform(D3DTS_PROJECTION, reinterpret_cast<const D3DMATRIX*>(&context->GetViewProjectionMatrix()));
        if (FAILED(device->SetTransform(D3DTS_WORLD, reinterpret_cast<const D3DMATRIX*>(&modelView)))) {
            return;
        }
        device->SetTexture(0, m_unk20C);
        device->SetStreamSource(0, m_pSkyVertexBuffer, 20);
        device->SetIndices(m_pSkyIndexBuffer, 0);
        device->SetTextureStageState(0, D3DTSS_COLOROP, 2);
        device->SetTextureStageState(0, D3DTSS_COLORARG1, 2);
        device->SetTextureStageState(0, D3DTSS_COLORARG2, 1);
        device->SetTextureStageState(0, D3DTSS_ALPHAOP, 2);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG1, 1);
        device->SetTextureStageState(1, D3DTSS_COLOROP, 1);
        device->SetTextureStageState(1, D3DTSS_ALPHAOP, 1);
        device->SetRenderState(D3DRS_CULLMODE, 1);
        device->SetRenderState(D3DRS_LIGHTING, 0);
        device->SetRenderState(D3DRS_FOGENABLE, s_uiFogEnable);
        device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
        device->DrawIndexedPrimitive(5, 0, m_unk55C, 0, m_unk560);
        device->SetRenderState(D3DRS_ZWRITEENABLE, 1);
    }
}

} // namespace Toshi
