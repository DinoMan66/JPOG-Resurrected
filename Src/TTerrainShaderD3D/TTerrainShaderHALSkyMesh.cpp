// TTerrainShaderHAL::InitSkyMesh: the dome of the sky.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include <math.h>
#include "TMath.h"
#include "TNewDelete.h"
#include "TRenderD3DInterface.h"

namespace Toshi {

// name: guess
struct TSkyVertex
{
    /* 0x00 */ TVector3 m_oPosition;
    /* 0x0C */ TVector2 m_oUV;
};

// Makes the vertices and the triangle strip of a dome with sizeZ rings of sizeX points each. scaleX is its height and scaleZ its radius.
// The high end dome gets one more point in each ring, at the place of the first one, so that its texture can go all the way around.
bool TTerrainShaderHAL::InitSkyMesh(unsigned int sizeX, unsigned int sizeZ, float scaleX, float scaleZ, bool highEnd,
                                    unsigned int& vertexBuffer, unsigned int& indexBuffer)
{
    unsigned short numVertices;
    unsigned short numIndices;
    if (!highEnd) {
        numVertices = sizeX * sizeZ;
        numIndices = (sizeX * 2 + 4) * (sizeZ - 1);
    } else {
        numVertices = sizeX * sizeZ + sizeZ;
        numIndices = (sizeX * 2 + 4) * (sizeZ - 1);
    }
    TRenderD3DInterface* renderer = GetRenderer();
    indexBuffer = numIndices - 2;
    vertexBuffer = numVertices;

    long result;
    if (highEnd) {
        if (m_pSkyVertexBuffer) {
            m_pSkyVertexBuffer->Release();
        }
        result = renderer->GetD3DDevice()->CreateVertexBuffer(numVertices * sizeof(TSkyVertex), D3DUSAGE_WRITEONLY, 0, D3DPOOL_MANAGED,
                                                              (void**)&m_pSkyVertexBuffer);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create a vertex buffer for the terrain static data!");
        if (result < 0) {
            return false;
        }
    } else {
        if (m_pSkyVertexBuffer) {
            m_pSkyVertexBuffer->Release();
        }
        result = renderer->GetD3DDevice()->CreateVertexBuffer(numVertices * sizeof(TSkyVertex), D3DUSAGE_WRITEONLY, 0, D3DPOOL_MANAGED,
                                                              (void**)&m_pSkyVertexBuffer);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create a vertex buffer for the terrain static data!");
        if (result < 0) {
            return false;
        }
    }
    if (m_pSkyIndexBuffer) {
        m_pSkyIndexBuffer->Release();
    }
    result = renderer->GetD3DDevice()->CreateIndexBuffer(numIndices * 2, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED,
                                                         (void**)&m_pSkyIndexBuffer);
    TRenderD3DInterface::TD3DAssert(result, "Failure to create an index buffer for the terrain static data!");
    if (result < 0) {
        return false;
    }

    float stepU = 1.0f / (float)sizeX;
    float stepV = 1.0f / scaleX;
    float angleStep = stepU * TMath::TWO_PI;
    unsigned int vertex = 0;
    unsigned int x;
    unsigned int z;
    if (!highEnd) {
        TSkyVertex* vertices = new TSkyVertex[sizeX * sizeZ];
        for (z = 0; z < sizeZ; z++) {
            float fraction = (float)z * (1.0f / (float)(sizeZ - 1));
            float height = scaleX * fraction;
            float radius = (float)cos(TMath::HALF_PI * fraction) * scaleZ;
            float angle = 0.0f;
            for (x = 0; x < sizeX; x++) {
                float sine = (float)sin(angle);
                float cosine = (float)cos(angle);
                vertices[vertex].m_oPosition.Set(radius * sine, -height, cosine * radius);
                vertices[vertex].m_oUV.Set(((float)cos(TMath::HALF_PI * fraction) * sine * 0.5f + 1.0f) * 0.5f, fraction * -0.5f + 0.75f);
                vertex++;
                angle += angleStep;
            }
        }
        TSkyVertex* buffer;
        result = m_pSkyVertexBuffer->Lock(0, 0, reinterpret_cast<unsigned char**>(&buffer), 0);
        TRenderD3DInterface::TD3DAssert(result, "Failure to lock VB for filling with static stream data!");
        if (result < 0) {
            delete[] vertices;
            return false;
        }
        for (unsigned int i = 0; i < numVertices; i++) {
            buffer[i] = vertices[i];
        }
        result = m_pSkyVertexBuffer->Unlock();
        TRenderD3DInterface::TD3DAssert(result, "Failure to unlock VB after filling with static stream data!");
        if (result < 0) {
            delete[] vertices;
            return false;
        }
        delete[] vertices;
    } else {
        TSkyVertex* vertices;
        result = m_pSkyVertexBuffer->Lock(0, 0, reinterpret_cast<unsigned char**>(&vertices), 0);
        TRenderD3DInterface::TD3DAssert(result, "Failure to lock VB for filling with static stream data!");
        if (result < 0) {
            return false;
        }
        for (z = 0; z < sizeZ; z++) {
            float fraction = (float)z * (1.0f / (float)(sizeZ - 1));
            float height = scaleX * fraction;
            float radius = (float)cos(TMath::HALF_PI * fraction) * scaleZ;
            float angle = 0.0f;
            for (x = 0; x < sizeX; x++) {
                vertices[vertex].m_oPosition.Set((float)sin(angle) * radius, -height, (float)cos(angle) * radius);
                vertices[vertex].m_oUV.Set((float)(x % sizeX) * stepU, 1.0f - height * stepV);
                vertex++;
                angle += angleStep;
            }
            vertices[vertex].m_oPosition.Set(radius * (float)sin(0.0), -height, radius * (float)cos(0.0));
            vertices[vertex].m_oUV.Set(1.0f, 1.0f - height * stepV);
            vertex++;
        }
        result = m_pSkyVertexBuffer->Unlock();
        TRenderD3DInterface::TD3DAssert(result, "Failure to unlock VB after filling with static stream data!");
        if (result < 0) {
            return false;
        }
    }

    // One strip; between two rings it goes on through triangles without an area
    unsigned int index = 0;
    unsigned short* indices;
    result = m_pSkyIndexBuffer->Lock(0, 0, reinterpret_cast<unsigned char**>(&indices), 0);
    TRenderD3DInterface::TD3DAssert(result, "Failure to lock IB for filling with static stream data!");
    if (result < 0) {
        return false;
    }
    if (!highEnd) {
        for (z = 0; z < sizeZ - 1; z++) {
            indices[index++] = z * sizeX;
            for (x = 0; x < sizeX; x++) {
                indices[index++] = z * sizeX + x;
                indices[index++] = (z + 1) * sizeX + x;
            }
            indices[index++] = z * sizeX;
            indices[index++] = (z + 1) * sizeX;
            indices[index++] = (z + 1) * sizeX;
        }
    } else {
        for (z = 0; z < sizeZ - 1; z++) {
            indices[index++] = z * (sizeX + 1);
            for (x = 0; x < sizeX + 1; x++) {
                indices[index++] = z * (sizeX + 1) + x;
                indices[index++] = (z + 1) * (sizeX + 1) + x;
            }
            indices[index++] = (z + 1) * (sizeX + 1) + x - 1;
        }
    }
    result = m_pSkyIndexBuffer->Unlock();
    TRenderD3DInterface::TD3DAssert(result, "Failure to unlock IB after filling with static stream data!");
    if (result < 0) {
        return false;
    }
    return true;
}

} // namespace Toshi
