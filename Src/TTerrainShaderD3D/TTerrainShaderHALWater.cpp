// TTerrainShaderHAL: the mesh of the water plane around the island.
#define TTERRAINSHADERD3D_EXPORTS
#include <string.h>
#include "TTerrainShaderD3D.h"
#include "TCString.h"

namespace Toshi {

enum { STATIC_VERTICES_SIZE = 17 * 17 * 8 };        // one 8 byte vertex for each point of a terrain section

extern const unsigned char g_1014d120[STATIC_VERTICES_SIZE];

// Both write the mesh when they get a buffer, and only count its vertices or indices when they get none. The mesh is a
// disc of sizeZ rings with sizeX points each; the high end water has smaller vertices.
int f10001db0(unsigned int sizeX, unsigned int sizeZ, float scaleX, float scaleZ, bool highEnd, void* vertices);
int f10002170(unsigned int sizeX, unsigned int sizeZ, unsigned short* indices);

// Makes the vertex buffer with the static part of the terrain vertices and the buffers of the water plane.
bool TTerrainShaderHAL::CreateWaterMesh(bool highEnd)
{
    TRenderD3DInterface* renderer = GetRenderer();
    if (m_apWaterVertexBuffers[0]) {
        m_apWaterVertexBuffers[0]->Release();
    }
    long result = renderer->GetD3DDevice()->CreateVertexBuffer(STATIC_VERTICES_SIZE, D3DUSAGE_WRITEONLY, 0, D3DPOOL_MANAGED,
                                                               (void**)&m_apWaterVertexBuffers[0]);
    TRenderD3DInterface::TD3DAssert(result, "Failure to create a vertex buffer for the terrain static data!");
    if (result < 0) {
        return false;
    }
    {
        TCString text;
        D3DVERTEXBUFFER_DESC desc;
        m_apWaterVertexBuffers[0]->GetDesc(&desc);
        m_apWaterVertexBuffers[0]->GetDesc(&desc);
    }

    if (m_apWaterVertexBuffers[1]) {
        m_apWaterVertexBuffers[1]->Release();
    }
    m_iNumWaterVertices = f10001db0(m_unk59C, m_unk5A0, m_unk5A4, m_unk5A8, highEnd, 0);
    if (highEnd) {
        result = renderer->GetD3DDevice()->CreateVertexBuffer(m_iNumWaterVertices * 8, D3DUSAGE_WRITEONLY, 0, D3DPOOL_MANAGED,
                                                              (void**)&m_apWaterVertexBuffers[1]);
    } else {
        result = renderer->GetD3DDevice()->CreateVertexBuffer(m_iNumWaterVertices * 24, D3DUSAGE_WRITEONLY, 0, D3DPOOL_MANAGED,
                                                              (void**)&m_apWaterVertexBuffers[1]);
    }
    TRenderD3DInterface::TD3DAssert(result, "Failure to create a vertex buffer for the terrain static data!");
    if (result < 0) {
        return false;
    }

    if (m_pWaterIndexBuffer) {
        m_pWaterIndexBuffer->Release();
    }
    m_iNumWaterIndices = f10002170(m_unk59C, m_unk5A0, 0);
    result = renderer->GetD3DDevice()->CreateIndexBuffer(m_iNumWaterIndices * 2, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED,
                                                         (void**)&m_pWaterIndexBuffer);
    TRenderD3DInterface::TD3DAssert(result, "Failure to create an index buffer for the terrain static data!");
    if (result < 0) {
        return false;
    }

    unsigned char* staticVertices;
    result = m_apWaterVertexBuffers[0]->Lock(0, 0, &staticVertices, 0);
    TRenderD3DInterface::TD3DAssert(result, "Failure to lock VB for filling with static stream data!");
    if (result < 0) {
        return false;
    }
    memcpy(staticVertices, g_1014d120, STATIC_VERTICES_SIZE);
    result = m_apWaterVertexBuffers[0]->Unlock();
    TRenderD3DInterface::TD3DAssert(result, "Failure to unlock VB after filling with static stream data!");
    if (result < 0) {
        return false;
    }

    unsigned char* vertices;
    result = m_apWaterVertexBuffers[1]->Lock(0, 0, &vertices, 0);
    TRenderD3DInterface::TD3DAssert(result, "Failure to lock VB for filling with static stream data!");
    if (result < 0) {
        return false;
    }
    f10001db0(m_unk59C, m_unk5A0, m_unk5A4, m_unk5A8, highEnd, vertices);
    result = m_apWaterVertexBuffers[1]->Unlock();
    TRenderD3DInterface::TD3DAssert(result, "Failure to unlock VB after filling with static stream data!");
    if (result < 0) {
        return false;
    }

    unsigned char* indices;
    result = m_pWaterIndexBuffer->Lock(0, 0, &indices, 0);
    TRenderD3DInterface::TD3DAssert(result, "Failure to lock IB for filling with static stream data!");
    if (result < 0) {
        return false;
    }
    f10002170(m_unk59C, m_unk5A0, (unsigned short*)indices);
    result = m_pWaterIndexBuffer->Unlock();
    TRenderD3DInterface::TD3DAssert(result, "Failure to unlock IB after filling with static stream data!");
    if (result < 0) {
        return false;
    }
    return true;
}

} // namespace Toshi
