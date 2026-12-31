// TGrassShaderHAL: drawing the grass that waits in the order table.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include <math.h>
#include "TIndexBlockResource.h"
#include "TIndexPoolResource.h"
#include "TKernelInterface.h"
#include "TMath.h"
#include "TRenderContextD3D.h"
#include "TRenderD3DInterface.h"
#include "TRenderPacket.h"
#include "TVertexBlockResource.h"
#include "TVertexPoolResource.h"
#include "d3dx8min.h"

namespace Toshi {

// names: guess
static DWORD s_dwHighEndFog = 1;
static DWORD s_dwLowEndFog = 1;
static bool s_bDrawHighEnd = true;
static TVector4 s_oWind(1.0f, 0.0f, 1.0f, 1.0f);                                        // constant 7 of the vertex shader
static TVector4 s_oGroundScale(1.0f / 1024.0f, 1.0f / 1024.0f, 1.0f, 1.0f);             // constant 6
static TVector4 s_oColour(1.0f, 1.0f, 1.0f, 1.0f);                                      // constant 5: the reflectance and the alpha
extern TVector4 g_1014c5f4;                                                             // constant 8

// The part of the fog colour's component in the D3D colour.  The other components are laid out the same way in both calls.
static inline DWORD GetFogColour(const TVector4& colour)
{
    return 0xFF000000 | ((unsigned int)(colour.x * 255.0f) << 16) | ((unsigned int)(colour.y * 255.0f) << 8) |
           (unsigned int)(colour.z * 255.0f);
}

void TGrassShaderHAL::Flush()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    if (m_pTerrain == 0) {
        return;
    }
    if (m_bHighEndGrass) {
        TRenderD3DInterface::TD3DAssert(device->SetVertexShader(GetVertexShaderHandle()), 0);
        TRenderD3DInterface::TD3DAssert(GetRenderer()->GetD3DDevice()->SetPixelShader(GetPixelShaderHandle()), 0);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, 1);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
        device->SetRenderState(D3DRS_SRCBLEND, 5);
        device->SetRenderState(D3DRS_DESTBLEND, 6);
        device->SetRenderState(D3DRS_ALPHAREF, 0x80);
        device->SetRenderState(D3DRS_ALPHAFUNC, 5);
        device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_CURRENT);
        device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TEXTURE);
        device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_CURRENT);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TEXTURE);
        device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
        device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        device->SetTextureStageState(1, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
        device->SetTextureStageState(1, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
        if (!m_bLightScattering) {
            // The fog of the fixed pipeline; the vertex shader gets its distances too
            device->SetVertexShaderConstant(8, &g_1014c5f4, 1);
            TRenderContext* context = GetRenderer()->GetCurrentRenderContext();
            float fogStart = context->m_fFogDistanceStart;
            float fogEnd = context->m_fFogDistanceEnd;
            DWORD fogColour = GetFogColour(context->m_oFogColour);
            device->SetRenderState(D3DRS_FOGENABLE, s_dwHighEndFog);
            device->SetRenderState(D3DRS_FOGCOLOR, fogColour);
            device->SetRenderState(D3DRS_FOGVERTEXMODE, 3);
            float start = 1.0f;
            float end = 0.0f;
            device->SetRenderState(D3DRS_FOGSTART, *reinterpret_cast<DWORD*>(&start));
            device->SetRenderState(D3DRS_FOGEND, *reinterpret_cast<DWORD*>(&end));
            float scale = 1.0f / (fogEnd - fogStart);
            TVector4 fog;
            fog.z = 1.0f;
            fog.w = 0.0f;
            fog.x = -scale;
            fog.y = fogEnd * scale;
            TVector4 zero(0.0f, 0.0f, 0.0f, 0.0f);
            device->SetVertexShaderConstant(10, &zero, 1);
            device->SetVertexShaderConstant(9, &fog, 1);
        } else {
            device->SetRenderState(D3DRS_FOGENABLE, 0);
            static TVector4 s_oNoFog(0.0f, 0.0f, 0.0f, 0.0f);
            device->SetVertexShaderConstant(9, &s_oNoFog, 1);
        }

        TRenderContextD3D* context = static_cast<TRenderContextD3D*>(GetRenderer()->GetCurrentRenderContext());
        TMatrix44 worldView = context->m_oWorldViewMatrix;
        D3DXMATRIX worldViewProjection;
        D3DXMatrixMultiply(&worldViewProjection, reinterpret_cast<D3DXMATRIX*>(&worldView),
                           reinterpret_cast<D3DXMATRIX*>(&context->GetViewProjectionMatrix()));
        D3DXMatrixTranspose(&worldViewProjection, &worldViewProjection);
        device->SetVertexShaderConstant(0, &worldViewProjection, 4);
        worldView.InvertOrthogonal();
        worldView.GetTranslate(m_oEyePosition);
    } else {
        TRenderContextD3D* context = static_cast<TRenderContextD3D*>(GetRenderer()->GetCurrentRenderContext());
        static TMatrix44 s_oIdentity = TMatrix44::IDENTITY;
        device->SetTransform(static_cast<D3DTRANSFORMSTATETYPE>(2), reinterpret_cast<D3DMATRIX*>(&s_oIdentity));                        // VIEW
        device->SetTransform(static_cast<D3DTRANSFORMSTATETYPE>(3), reinterpret_cast<D3DMATRIX*>(&context->GetViewProjectionMatrix()));   // PROJECTION
        device->SetTransform(static_cast<D3DTRANSFORMSTATETYPE>(256), reinterpret_cast<D3DMATRIX*>(&context->m_oModelViewMatrix));      // WORLD
        device->SetTextureStageState(0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
        device->SetTextureStageState(0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
        device->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
        device->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
        device->SetTextureStageState(0, D3DTSS_MIPFILTER, 1);
        device->SetTextureStageState(1, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
        device->SetTextureStageState(1, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
        device->SetTextureStageState(1, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
        device->SetTextureStageState(1, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
        device->SetTextureStageState(1, D3DTSS_MIPFILTER, 1);
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(60), 0xFFFFFFFF);            // TEXTUREFACTOR
        device->SetTextureStageState(0, D3DTSS_COLOROP, 2);
        device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_CURRENT);
        device->SetTextureStageState(0, D3DTSS_ALPHAOP, 14);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG2, 3);
        device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
        device->SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
        device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        device->SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
        device->SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
        device->SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        device->SetRenderState(D3DRS_SPECULARENABLE, 0);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, 1);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
        device->SetRenderState(D3DRS_SRCBLEND, 5);
        device->SetRenderState(D3DRS_DESTBLEND, 6);
        device->SetRenderState(D3DRS_ALPHAREF, 0x80);
        device->SetRenderState(D3DRS_ALPHAFUNC, 5);
        device->SetRenderState(D3DRS_CULLMODE, 1);
        float fogStart = context->m_fFogDistanceStart;
        float fogEnd = context->m_fFogDistanceEnd;
        DWORD fogColour = GetFogColour(context->m_oFogColour);
        device->SetRenderState(D3DRS_FOGENABLE, s_dwLowEndFog);
        device->SetRenderState(D3DRS_FOGCOLOR, fogColour);
        device->SetRenderState(D3DRS_FOGVERTEXMODE, 3);
        device->SetRenderState(D3DRS_FOGSTART, *reinterpret_cast<DWORD*>(&fogStart));
        device->SetRenderState(D3DRS_FOGEND, *reinterpret_cast<DWORD*>(&fogEnd));
        device->SetVertexShader(0x202);
        device->SetPixelShader(0);
    }

    device->SetRenderState(D3DRS_ZWRITEENABLE, 1);
    m_oOrderTable.Render();
    GetRenderer()->GetD3DDevice()->SetPixelShader(0);
    device->SetRenderState(D3DRS_FOGENABLE, 0);
}

// Draws one mesh. Far grass is thinner: its alpha goes down with the distance, and beyond the last distance it is not drawn.
void TGrassShaderHAL::Render(TRenderPacket* packet)
{
    if (m_bHighEndGrass == true) {
        TRenderD3DInterface* renderer = GetRenderer();
        IDirect3DDevice8* device = renderer->GetD3DDevice();
        TGrassMeshHAL* mesh = static_cast<TGrassMeshHAL*>(packet->GetMesh());
        renderer->GetCurrentRenderContext();                // the original does not use it
        TVector3 offset = mesh->m_oUnk40;
        offset.z += -1.0f;
        device->SetVertexShaderConstant(4, &offset, 1);
        TVector3 eye = m_oEyePosition;
        if (m_bLightScattering) {
            SetTerrainScatteringConstantsGrass(mesh->GetAverageWorldspaceCentre(), eye, &s_oColour.x);
        }
        eye.Subtract(mesh->m_oUnk40);
        float distance = eye.MagnitudeSq();
        if (distance >= m_unkD8) {
            return;
        }
        DWORD alpha;
        if (distance <= m_unkD4) {
            s_oColour.w = 1.0f;
            alpha = 0x80;
        } else {
            s_oColour.w = 1.0f + -m_unkDC * ((float)sqrt(distance) - m_fAlphaNear);
            alpha = (unsigned int)(128.0f * s_oColour.w);
        }
        device->SetRenderState(D3DRS_ALPHAREF, alpha);
        device->SetVertexShaderConstant(5, &s_oColour, 1);
        device->SetVertexShaderConstant(6, &s_oGroundScale, 1);
        float time = renderer->GetKernelInterface()->GetSystemTimer()->GetCurrent();
        s_oWind.x = (float)sin(mesh->m_oUnk40.x + time) * (1.0f / 6.0f) * m_unk44.x;
        s_oWind.z = ((float)cos(mesh->m_oUnk40.z + time) + 0.5f) * (1.0f / 6.0f) * m_unk44.z;
        device->SetVertexShaderConstant(7, &s_oWind, 1);

        TVertexBlockResource::HALBuffer vertices;
        TIndexBlockResource::HALBuffer indices;
        if (mesh->m_unk3C == 0) {
            TVertexPoolResource* vertexPool = static_cast<TVertexPoolResource*>(m_pType1VertexPool);
            TIndexPoolResource* indexPool = static_cast<TIndexPoolResource*>(m_pType1IndexPool);
            vertexPool->GetHAL(&vertices);
            indexPool->GetHAL(&indices);
            HRESULT result = device->SetStreamSource(0, vertices.m_apD3DBuffers[0], 20);
            TRenderD3DInterface::TD3DAssert(result, 0);
            result = device->SetStreamSource(1, mesh->GetDynamicVertexBuffer(), 4);
            TRenderD3DInterface::TD3DAssert(result, 0);
            result = device->SetIndices(indices.m_pD3DIndexBuffer, 0);
            TRenderD3DInterface::TD3DAssert(result, 0);
            if (s_bDrawHighEnd == true) {
                result = device->DrawIndexedPrimitive(4, 0, vertexPool->GetNumVertices(),
                                                      indices.m_usIndexOffset, indexPool->GetNumIndices() / 3);
            }
            TRenderD3DInterface::TD3DAssert(result, 0);
        }
    } else {
        TRenderD3DInterface* renderer = GetRenderer();
        IDirect3DDevice8* device = renderer->GetD3DDevice();
        TGrassMeshHAL* mesh = static_cast<TGrassMeshHAL*>(packet->GetMesh());
        TMatrix44 view = renderer->GetCurrentRenderContext()->m_oWorldViewMatrix;
        view.InvertOrthogonal();
        TVector3 eye;
        view.GetTranslate(eye);
        eye.Subtract(mesh->m_oUnk40);
        float distance = eye.Magnitude();
        distance = TMath::Max(distance, m_fAlphaNear);
        distance = TMath::Min(distance, m_fAlphaFar);
        float alpha = 1.0f - (distance - m_fAlphaNear) / (m_fAlphaFar - m_fAlphaNear);
        if (alpha <= 0.0f) {
            return;
        }
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(60), ((unsigned int)(255.0f * alpha) << 24) | 0xFFFFFF);      // TEXTUREFACTOR
        TIndexPoolResource* indexPool = static_cast<TIndexPoolResource*>(m_pType1IndexPool);
        TIndexBlockResource::HALBuffer indices;
        indexPool->GetHAL(&indices);
        device->SetStreamSource(0, mesh->GetDynamicVertexBuffer(), 28);
        device->SetIndices(indices.m_pD3DIndexBuffer, 0);
        device->DrawIndexedPrimitive(4, 0, 1024, indices.m_usIndexOffset, indexPool->GetNumIndices() / 3);
    }
}

} // namespace Toshi
