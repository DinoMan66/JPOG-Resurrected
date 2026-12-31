// TSpriteShaderHAL: draws one mesh.
#define TSPRITESHADERD3D_EXPORTS
#include "TSpriteShaderD3D.h"
#include "TNewDelete.h"
#include "TRenderContextD3D.h"
#include "TRenderD3DInterface.h"
#include "TRenderPacket.h"
#include "TIndexPoolResource.h"
#include "TVertexPoolResource.h"

extern "C" D3DMATRIX* __stdcall D3DXMatrixMultiply(D3DMATRIX* out, const D3DMATRIX* a, const D3DMATRIX* b);
extern "C" D3DMATRIX* __stdcall D3DXMatrixTranspose(D3DMATRIX* out, const D3DMATRIX* matrix);

namespace Toshi {

void TSpriteShaderHAL::Render(TRenderPacket* packet)
{
    TRenderD3DInterface* renderer = (TRenderD3DInterface*)m_pRenderer;
    IDirect3DDevice8* device = renderer->GetD3DDevice();
    TSpriteMeshHAL* mesh = (TSpriteMeshHAL*)packet->GetMesh();
    if (mesh->IsDying())
    {
        return;
    }
    TRenderContextD3D* context = (TRenderContextD3D*)renderer->GetCurrentRenderContext();
    TSpriteMaterial* material = (TSpriteMaterial*)mesh->TMesh::GetMaterial();
    material->PreRender();
    if (m_unk12C)
    {
        TVector4 colour(1.0f, 1.0f, 1.0f, 1.0f);
        device->SetVertexShaderConstant(4, &colour, 1);
        TMatrix44 transform;
        D3DXMatrixMultiply((D3DMATRIX*)&transform, (const D3DMATRIX*)&packet->GetModelViewMatrix(), (const D3DMATRIX*)&context->GetViewProjectionMatrix());
        D3DXMatrixTranspose((D3DMATRIX*)&transform, (const D3DMATRIX*)&transform);
        device->SetVertexShaderConstant(0, &transform, 4);
    }
    else
    {
        TRenderContextD3D* currentContext = (TRenderContextD3D*)m_pRenderer->GetCurrentRenderContext();
        static TMatrix44 s_oIdentity = TMatrix44::IDENTITY;
        TMatrix44 transform;            // computed by the original too, and not used
        D3DXMatrixMultiply((D3DMATRIX*)&transform, (const D3DMATRIX*)&packet->GetModelViewMatrix(), (const D3DMATRIX*)&currentContext->GetViewProjectionMatrix());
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
    TRenderD3DInterface::TD3DAssert(device->SetRenderState(D3DRS_ZBIAS, 0), 0);

    TVertexBlockResource::HALBuffer vertices;
    TIndexBlockResource::HALBuffer indices;
    TVertexPoolResource* vertexPool = (TVertexPoolResource*)mesh->f10001f40();
    TIndexPoolResource* indexPool = (TIndexPoolResource*)mesh->f10001f30();
    vertexPool->GetHAL(&vertices);
    indexPool->GetHAL(&indices);
    TRenderD3DInterface::TD3DAssert(device->SetStreamSource(0, vertices.m_apD3DBuffers[0], 24), 0);
    HRESULT result = device->SetIndices(indices.m_pD3DIndexBuffer, vertices.m_usVertexOffset);
    TRenderD3DInterface::TD3DAssert(result, 0);
    if (material->m_unk44 == 1)
    {
        result = device->DrawIndexedPrimitive(D3DPT_LINELIST, 0, vertexPool->GetNumVertices(), mesh->m_usFirstIndex, mesh->m_unk3E / 2);
    }
    else if (material->m_unk44 == 0)
    {
        if (indexPool->GetFlags() & 8)
        {
            result = device->DrawIndexedPrimitive(D3DPT_TRIANGLESTRIP, 0, vertexPool->GetNumVertices(), mesh->m_usFirstIndex, mesh->m_unk3E - 2);
        }
        else
        {
            result = device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, vertexPool->GetNumVertices(), mesh->m_usFirstIndex, mesh->m_unk3E / 3);
        }
    }
    TRenderD3DInterface::TD3DAssert(result, 0);
    material->PostRender();
}

} // namespace Toshi
