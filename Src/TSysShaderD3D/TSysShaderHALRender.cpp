// TSysShaderHAL: draws one mesh.
#define TSYSSHADERD3D_EXPORTS
#include "TSysShaderD3D.h"
#include "TNewDelete.h"
#include "TRenderContextD3D.h"
#include "TRenderD3DInterface.h"
#include "TRenderPacket.h"
#include "TIndexPoolResource.h"
#include "TVertexPoolResource.h"

extern "C" D3DMATRIX* __stdcall D3DXMatrixMultiply(D3DMATRIX* out, const D3DMATRIX* a, const D3DMATRIX* b);
extern "C" D3DMATRIX* __stdcall D3DXMatrixTranspose(D3DMATRIX* out, const D3DMATRIX* matrix);

namespace Toshi {

extern bool g_10009100;                 // true in the file: the meshes are drawn

void TSysShaderHAL::Render(TRenderPacket* packet)
{
    TRenderD3DInterface* renderer = (TRenderD3DInterface*)m_pRenderer;
    IDirect3DDevice8* device = renderer->GetD3DDevice();
    TSysMeshHAL* mesh = (TSysMeshHAL*)packet->GetMesh();
    if (mesh->IsDying())
    {
        return;
    }
    TRenderContextD3D* context = (TRenderContextD3D*)renderer->GetCurrentRenderContext();
    if (m_bHighEnd)
    {
        device->SetVertexShaderConstant(4, &((TSysMaterial*)mesh->TMesh::GetMaterial())->m_oColour, 1);
        SetVertexShaderScatteringConstants();
        TMatrix44 transform;
        D3DXMatrixMultiply((D3DMATRIX*)&transform, (const D3DMATRIX*)&packet->GetModelViewMatrix(), (const D3DMATRIX*)&context->GetViewProjectionMatrix());
        D3DXMatrixTranspose((D3DMATRIX*)&transform, (const D3DMATRIX*)&transform);
        device->SetVertexShaderConstant(0, &transform, 4);
        TMatrix44 modelView;
        D3DXMatrixTranspose((D3DMATRIX*)&modelView, (const D3DMATRIX*)&packet->GetModelViewMatrix());
        device->SetVertexShaderConstant(17, &modelView, 4);
        TMatrix44 inverse = packet->GetModelViewMatrix();
        inverse.Invert();
        device->SetVertexShaderConstant(21, &inverse.m_f41, 1);     // where the eye is, seen from the model
    }
    else
    {
        TRenderContextD3D* currentContext = (TRenderContextD3D*)m_pRenderer->GetCurrentRenderContext();
        static TMatrix44 s_oIdentity = TMatrix44::IDENTITY;
        device->SetTransform(D3DTS_PROJECTION, (const D3DMATRIX*)&currentContext->GetViewProjectionMatrix());
        device->SetTransform(D3DTS_WORLD, (const D3DMATRIX*)&packet->GetModelViewMatrix());
        device->SetTransform(D3DTS_VIEW, (const D3DMATRIX*)&s_oIdentity);
        device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_CURRENT);
        device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
        device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
        device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    }
    TRenderD3DInterface::TD3DAssert(device->SetRenderState(D3DRS_ZBIAS, mesh->m_ulZBias), 0);

    TVertexBlockResource::HALBuffer vertices;
    TIndexBlockResource::HALBuffer indices;
    TVertexPoolResource* vertexPool = (TVertexPoolResource*)mesh->GetVertexPool();
    TIndexPoolResource* indexPool = (TIndexPoolResource*)mesh->GetIndexPool();
    vertexPool->GetHAL(&vertices);
    indexPool->GetHAL(&indices);
    TRenderD3DInterface::TD3DAssert(device->SetStreamSource(0, vertices.m_apD3DBuffers[0], 24), 0);
    HRESULT result = device->SetIndices(indices.m_pD3DIndexBuffer, vertices.m_usVertexOffset);
    TRenderD3DInterface::TD3DAssert(result, 0);
    if (g_10009100 == true)
    {
        if (indexPool->GetFlags() & 8)
        {
            result = device->DrawIndexedPrimitive(D3DPT_TRIANGLESTRIP, 0, vertexPool->GetNumVertices(), indices.m_usIndexOffset, indexPool->GetNumIndices() - 2);
        }
        else
        {
            result = device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, vertexPool->GetNumVertices(), indices.m_usIndexOffset, indexPool->GetNumIndices() / 3);
        }
    }
    TRenderD3DInterface::TD3DAssert(result, 0);
    TRenderD3DInterface::TD3DAssert(device->SetRenderState(D3DRS_ZBIAS, 0), 0);
}

// The colour of the fog as a Direct3D colour.  name: guess
static inline DWORD FogColourToD3D(const TVector4& colour)
{
    return 0xFF000000 | ((DWORD)(colour.x * 255.0f) << 16) | ((DWORD)(colour.y * 255.0f) << 8) | (DWORD)(colour.z * 255.0f);
}

// Sets the states that all meshes share, and draws what waits in the order table
void TSysShaderHAL::Flush()
{
    Validate();
    TRenderD3DInterface* renderer = (TRenderD3DInterface*)m_pRenderer;
    IDirect3DDevice8* device = renderer->GetD3DDevice();
    device->SetTextureStageState(0, D3DTSS_MINFILTER, 2);
    device->SetTextureStageState(0, D3DTSS_MAGFILTER, 2);
    device->SetTextureStageState(0, D3DTSS_MIPFILTER, 1);
    TRenderContextD3D* context = (TRenderContextD3D*)m_pRenderer->GetCurrentRenderContext();
    if (!m_bHighEnd)
    {
        device->SetVertexShader(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        static TMatrix44 s_oIdentity = TMatrix44::IDENTITY;
        TMatrix44 modelView = context->GetModelViewMatrix();
        modelView.InvertOrthogonal();
        modelView.InvertOrthogonal();
        device->SetTransform(D3DTS_VIEW, (const D3DMATRIX*)&s_oIdentity);
        device->SetTransform(D3DTS_PROJECTION, (const D3DMATRIX*)&context->GetViewProjectionMatrix());
        TRenderD3DInterface::TD3DAssert(device->SetTransform(D3DTS_WORLD, (const D3DMATRIX*)&modelView), 0);
        device->SetPixelShader(0);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, 0);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, 1);
        device->SetRenderState(D3DRS_ALPHAREF, 1);
        device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
        device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_CURRENT);
        device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
        device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
        device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        device->SetRenderState(D3DRS_SPECULARENABLE, 0);
        device->SetRenderState(D3DRS_LIGHTING, 0);
        float fogStart;
        float fogEnd;
        context->GetFogDistance(fogStart, fogEnd);
        DWORD fogColour = FogColourToD3D(context->GetFogColour());
        device->SetRenderState(D3DRS_FOGENABLE, 1);
        device->SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_LINEAR);
        device->SetRenderState(D3DRS_FOGCOLOR, fogColour);
        device->SetRenderState(D3DRS_FOGSTART, *(DWORD*)&fogStart);
        device->SetRenderState(D3DRS_FOGEND, *(DWORD*)&fogEnd);
    }
    else
    {
        TRenderD3DInterface::TD3DAssert(device->SetPixelShader(0), 0);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, 0);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, 1);
        device->SetRenderState(D3DRS_ALPHAREF, 1);
        device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
        device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_CURRENT);
        device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
        device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
        device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        device->SetRenderState(D3DRS_SPECULARENABLE, m_bLightScattering);
        device->SetRenderState(D3DRS_LIGHTING, 0);
        if (m_bLightScattering == true)
        {
            TRenderD3DInterface::TD3DAssert(device->SetVertexShader(m_dwScatteringVertexShader), 0);
            TRenderD3DInterface::TD3DAssert(device->SetPixelShader(m_dwScatteringPixelShader), 0);
            SetVertexShaderScatteringConstants();
        }
        else
        {
            // The vertex shader works out the fog: 1 where it starts and 0 where it ends
            TRenderD3DInterface::TD3DAssert(device->SetVertexShader(m_dwVertexShader), 0);
            SetVertexShaderScatteringConstants();
            float fogStart;
            float fogEnd;
            context->GetFogDistance(fogStart, fogEnd);
            DWORD fogColour = FogColourToD3D(context->GetFogColour());
            device->SetRenderState(D3DRS_FOGENABLE, 1);
            device->SetRenderState(D3DRS_FOGCOLOR, fogColour);
            device->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
            device->SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE);
            device->SetRenderState(D3DRS_RANGEFOGENABLE, 0);
            float start = 1.0f;
            float end = 0.0f;
            device->SetRenderState(D3DRS_FOGSTART, *(DWORD*)&start);
            device->SetRenderState(D3DRS_FOGEND, *(DWORD*)&end);
            TVector4 fog(fogStart, 1.0f / (fogEnd - fogStart), 1.0f, 0.0f);
            device->SetVertexShaderConstant(34, &fog, 1);
        }
    }
    m_oOrderTable.Render();
    device->SetRenderState(D3DRS_ALPHATESTENABLE, 0);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
    if (!m_bLightScattering)
    {
        device->SetRenderState(D3DRS_FOGENABLE, 0);
    }
    else
    {
        device->SetPixelShader(0);
    }
}

} // namespace Toshi
