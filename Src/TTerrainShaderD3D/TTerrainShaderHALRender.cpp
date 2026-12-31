// TTerrainShaderHAL: drawing one mesh of the terrain.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TIndexBlockResource.h"
#include "TIndexPoolResource.h"
#include "TRenderPacket.h"
#include "TVertexBlockResource.h"
#include "TVertexPoolResource.h"

namespace Toshi {

enum { NUM_LODS = 4, NUM_SIDES = 4 };                                               // names: guess

extern const unsigned short g_10049380[NUM_LODS];                                   // indices of a whole mesh for each LOD
extern const unsigned short g_10049388[NUM_LODS];                                   // and its highest vertex
extern const unsigned short g_100489c0[NUM_LODS][NUM_LODS][NUM_SIDES];              // the same for a quarter: the LOD, the LOD next to it
extern const unsigned short g_10048a40[NUM_LODS][NUM_LODS][NUM_SIDES];              // on that side, the side

// Draws the mesh in one piece, or in four quarters when a mesh next to it has a coarser level of detail.
// name: guess (inlined three times in Render)
static inline HRESULT DrawMesh(IDirect3DDevice8* device, TTerrainMesh* mesh, IDirect3DIndexBuffer8** wholeBuffers,
                               IDirect3DIndexBuffer8* (*quarterBuffers)[NUM_LODS][NUM_SIDES])
{
    HRESULT result;
    unsigned char lod;
    unsigned char neighbours[NUM_SIDES];
    bool uniform;
    mesh->GetLODs(&lod, &neighbours[0], &neighbours[1], &neighbours[2], &neighbours[3], &uniform);
    if (uniform) {
        device->SetIndices(wholeBuffers[lod], 0);
        unsigned int maxVertex = g_10049388[lod];
        unsigned int numTriangles = g_10049380[lod] - 2;
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(8), 3);              // FILLMODE
        result = device->DrawIndexedPrimitive(5, 0, maxVertex + 1, 0, numTriangles);
    } else {
        for (unsigned int side = 0; side < NUM_SIDES; side++) {
            if (lod > neighbours[side]) {
                neighbours[side] = lod;
            }
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(8), 3);
            device->SetIndices(quarterBuffers[lod][neighbours[side]][side], 0);
            unsigned int maxVertex = g_10048a40[lod][neighbours[side]][side];
            unsigned int numTriangles = g_100489c0[lod][neighbours[side]][side] - 2;
            result = device->DrawIndexedPrimitive(5, 0, maxVertex + 1, 0, numTriangles);
        }
    }
    return result;
}

void TTerrainShaderHAL::Render(TRenderPacket* packet)
{
    TRenderD3DInterface* renderer = GetRenderer();
    IDirect3DDevice8* device = renderer->GetD3DDevice();
    TTerrainMesh* mesh = static_cast<TTerrainMesh*>(packet->GetMesh());
    if (mesh->IsDying()) {
        return;
    }
    renderer->GetCurrentRenderContext();                // the original does not use it
    TVertexBlockResource::HALBuffer vertices;
    TIndexBlockResource::HALBuffer indices;
    TVertexPoolResource* vertexPool = static_cast<TVertexPoolResource*>(mesh->GetVertexPool());
    TIndexPoolResource* indexPool = static_cast<TIndexPoolResource*>(mesh->GetIndexPool());
    vertexPool->GetHAL(&vertices);
    indexPool->GetHAL(&indices);

    if (!IsHighEndTerrain()) {
        if (IsTerrainDetailPass()) {
            TRenderD3DInterface::TD3DAssert(device->SetStreamSource(0, vertices.m_apD3DBuffers[0], 28), 0);
            device->SetTexture(0, m_pLowEndTerrainTexture);
            device->SetTexture(1, m_unk208);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 2);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(2), 2);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(3), 1);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(4), 2);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(5), 2);
            device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 4);
            device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(2), 1);
            device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(3), 2);
            device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(4), 2);
            device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(5), 1);
            device->SetTextureStageState(2, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 1);
            device->SetTextureStageState(2, static_cast<D3DTEXTURESTAGESTATETYPE>(4), 1);
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(29), 0);         // SPECULARENABLE
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(27), 0);         // ALPHABLENDENABLE
            DrawMesh(device, mesh, m_apUnkD8, m_apUnkE8);
        } else {
            TRenderD3DInterface::TD3DAssert(device->SetStreamSource(0, vertices.m_apD3DBuffers[0], 20), 0);
            device->SetTexture(0, m_pLowEndTerrainTexture);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 2);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(2), 2);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(3), 3);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(4), 2);
            device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(5), 2);
            device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(1), 1);
            device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(4), 1);
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(29), 0);
            device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(27), 0);
            DrawMesh(device, mesh, m_apUnkD8, m_apUnkE8);
        }
    } else {
        device->SetStreamSource(0, vertices.m_apD3DBuffers[0], 4);
        TRenderD3DInterface::TD3DAssert(device->SetStreamSource(1, m_apWaterVertexBuffers[0], 8), 0);
        TVector4 constants(mesh->GetPosition().x, mesh->GetPosition().y, mesh->GetPosition().z, 0.0f);
        constants.y = 16.0f - constants.y;
        device->SetVertexShaderConstant(4, &constants, 1);
        constants.y = -31.875f;
        device->SetVertexShaderConstant(5, &constants, 1);
        TRenderD3DInterface::TD3DAssert(DrawMesh(device, mesh, m_apUnkD8, m_apUnkE8), 0);
    }
}

} // namespace Toshi
