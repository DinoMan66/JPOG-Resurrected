// TGrassShaderHAL::CreateMeshType1: the vertices and indices of the first mesh type, 128 tufts of grass that stand
// turned at random on one section of the terrain.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TNewDelete.h"
#include "TIndexFactoryResourceInterface.h"
#include "TIndexPoolResourceInterface.h"
#include "TMath.h"
#include "TRandom.h"
#include "TVertexFactoryResourceInterface.h"
#include "TVertexPoolResourceInterface.h"

namespace Toshi {

// A vertex of the grass.  name: guess
struct TGrassVertex
{
    /* 0x00 */ TVector3 m_oPosition;
    /* 0x0C */ TVector2 m_oUV;
};

extern TVector2 g_1014c620[128];            // the places of the tufts, from 0 to 1
extern TGrassVertex g_1014ca20[8];          // the two crossed pictures of a tuft

void TGrassShaderHAL::CreateMeshType1()
{
    TRandom random;
    if (m_bHighEndGrass && m_pType1VertexPool == 0) {
        m_pType1VertexPool = m_pVertexFactory->CreatePool(1024, 1);
    }
    if (m_pType1IndexPool == 0) {
        m_pType1IndexPool = static_cast<TIndexFactoryResourceInterface*>(m_pIndexFactory)->CreatePool(3072, 0x11);
    }

    TVertexPoolResourceInterface::LockBuffer vertexBuffer;
    TIndexPoolResourceInterface::LockBuffer indexBuffer;
    m_pType1Centres = new TVector2[128];
    for (unsigned int i = 0; i < 128; i++) {
        m_pType1Centres[i].x = g_1014c620[i].x * TYPE1PATCHSIZEX;
        m_pType1Centres[i].y = g_1014c620[i].y * TYPE1PATCHSIZEZ;
    }

    unsigned int vertex = 0;
    if (m_bHighEndGrass && m_pType1VertexPool->Lock(&vertexBuffer) == true) {
        TGrassVertex* vertices = reinterpret_cast<TGrassVertex*>(vertexBuffer.m_apStreams[0]);
        for (unsigned int tuft = 0; tuft < 128; tuft++) {
            float height = random.GetFloat() * 0.5f + 0.5f;
            float width = random.GetFloat() * 1.1f + 1.1f;
            float sine;
            float cosine;
            TMath::SinCos(random.GetFloat() * TMath::HALF_PI, sine, cosine);
            for (unsigned int corner = 0; corner < 8; corner++) {
                TVector3 position = g_1014ca20[corner].m_oPosition;
                position.x *= width;
                position.y *= height;
                position.z *= width;
                float x = position.x * cosine - position.z * sine;
                float z = position.x * sine + position.z * cosine;
                position.x = x + m_pType1Centres[tuft].x;
                position.z = z + m_pType1Centres[tuft].y;
                vertices[vertex + corner].m_oPosition = position;
                vertices[vertex + corner].m_oUV = g_1014ca20[corner].m_oUV;
            }
            vertex += 8;
        }
        m_pType1VertexPool->Unlock(vertex);
    }

    // Two squares for each tuft
    vertex = 0;
    unsigned int index = 0;
    if (m_pType1IndexPool->Lock(&indexBuffer) == true) {
        unsigned short* indices = indexBuffer.m_pIndices;
        for (unsigned int tuft = 0; tuft < 128; tuft++) {
            indices[index] = vertex;
            indices[index + 1] = vertex + 1;
            indices[index + 2] = vertex + 2;
            indices[index + 3] = vertex;
            indices[index + 4] = vertex + 2;
            indices[index + 5] = vertex + 3;
            indices[index + 6] = vertex + 4;
            indices[index + 7] = vertex + 5;
            indices[index + 8] = vertex + 6;
            indices[index + 9] = vertex + 4;
            indices[index + 10] = vertex + 6;
            indices[index + 11] = vertex + 7;
            vertex += 8;
            index += 12;
        }
        m_pType1IndexPool->Unlock(index);
    }
}

} // namespace Toshi
