// TGrassMeshHAL::ComputeHeightStream: puts the tufts of a mesh on the ground.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TMath.h"
#include "TRandom.h"
#include "TRenderD3DInterface.h"
#include "TTerrainInterface.h"

namespace Toshi {

enum { NUM_TUFTS = 128, NUM_TUFT_VERTICES = 8 };

// A vertex of a tuft.  name: guess
struct TGrassVertex
{
    /* 0x00 */ TVector3 m_oPosition;
    /* 0x0C */ TVector2 m_oUV;
};

// A vertex of the mesh when the grass shader has no vertex shader.  name: guess
struct TLowEndGrassVertex
{
    /* 0x00 */ TVector3 m_oPosition;
    /* 0x0C */ TVector2 m_oUV;
    /* 0x14 */ TVector2 m_oGroundUV;            // in the texture of the terrain
};

extern TGrassVertex g_1014ca20[NUM_TUFT_VERTICES];          // the two crossed pictures of a tuft

// With the vertex shader the stream holds only the height of each vertex. Without it the tufts are built here; their sizes and
// directions come from the position, so that a mesh looks the same every time.
bool TGrassMeshHAL::ComputeHeightStream()
{
    TTerrainInterface* terrain = static_cast<TGrassShaderHAL*>(m_pShader)->f100119a0();
    if (terrain == 0) {
        return true;
    }
    if (!Allocate()) {
        return false;
    }

    if (!static_cast<TGrassShaderHAL*>(Parent())->HighEndGrassStatus()) {
        unsigned int vertex = 0;
        TRandom random;                         // the original does not use it
        TVector2* centres = static_cast<TGrassShaderHAL*>(m_pShader)->GetType1CentreArray();
        TLowEndGrassVertex* vertices;
        long result = m_pDynamicVertexBuffer->Lock(0, 0, reinterpret_cast<unsigned char**>(&vertices), 0);
        TRenderD3DInterface::TD3DAssert(result, "Couldn't lock grass vertex buffer!");
        if (result < 0) {
            return false;
        }
        m_oAverageWorldspaceCentre.y = 0.0f;
        for (unsigned int tuft = 0; tuft < NUM_TUFTS; tuft++) {
            float ground = -terrain->GetLODHeight(centres[tuft].x + m_oUnk40.x, centres[tuft].y + m_oUnk40.z);
            float x = centres[tuft].x + m_oUnk40.x;
            float z = centres[tuft].y + m_oUnk40.z;
            float seed1 = (17.0f * x + 13.0f * z) * (1.0f / 19.0f);
            float seed2 = (19.0f * x + 11.0f * z) * (1.0f / 17.0f);
            float height = (seed1 - TMath::FloorToInt(seed1)) * 0.6f + 0.4f;
            float width = (seed2 - TMath::FloorToInt(seed2)) * 1.1f + 1.1f;
            float sine;
            float cosine;
            TMath::SinCos((width - TMath::FloorToInt(width)) * TMath::HALF_PI, sine, cosine);
            for (unsigned int corner = 0; corner < NUM_TUFT_VERTICES; corner++) {
                TVector3 position = g_1014ca20[corner].m_oPosition;
                vertices[vertex + corner].m_oPosition.Set(
                    centres[tuft].x + m_oUnk40.x + (position.x * cosine - position.z * sine) * width,
                    position.y * height + ground,
                    centres[tuft].y + m_oUnk40.z + (position.x * sine + position.z * cosine) * width);
                vertices[vertex + corner].m_oUV = g_1014ca20[corner].m_oUV;
                vertices[vertex + corner].m_oGroundUV.Set((centres[tuft].x + m_oUnk40.x) * (1.0f / 1024.0f),
                                                          (centres[tuft].y + m_oUnk40.z) * (1.0f / 1024.0f));
            }
            vertex += NUM_TUFT_VERTICES;
            m_oAverageWorldspaceCentre.y -= ground;
        }
        m_oAverageWorldspaceCentre.y *= 1.0f / NUM_TUFTS;
        m_pDynamicVertexBuffer->Unlock();
    } else {
        unsigned int vertex = 0;
        TRandom random;                         // nor this one
        TVector2* centres = static_cast<TGrassShaderHAL*>(m_pShader)->GetType1CentreArray();
        float* heights;
        long result = m_pDynamicVertexBuffer->Lock(0, 0, reinterpret_cast<unsigned char**>(&heights), 0);
        TRenderD3DInterface::TD3DAssert(result, "Couldn't lock grass vertex buffer!");
        if (result < 0) {
            return false;
        }
        m_oAverageWorldspaceCentre.y = 0.0f;
        for (unsigned int tuft = 0; tuft < NUM_TUFTS; tuft++) {
            float height = -terrain->GetLODHeight(centres[tuft].x + m_oUnk40.x, centres[tuft].y + m_oUnk40.z);
            heights[vertex] = height;
            heights[vertex + 1] = height;
            heights[vertex + 2] = height;
            heights[vertex + 3] = height;
            heights[vertex + 4] = height;
            heights[vertex + 5] = height;
            heights[vertex + 6] = height;
            heights[vertex + 7] = height;
            vertex += NUM_TUFT_VERTICES;
            m_oAverageWorldspaceCentre.y -= height;
        }
        m_oAverageWorldspaceCentre.y *= 1.0f / NUM_TUFTS;
        m_pDynamicVertexBuffer->Unlock();
    }
    m_oAverageWorldspaceCentre.x = m_oUnk40.x + 8.0f;
    m_oAverageWorldspaceCentre.z = m_oUnk40.z + 8.0f;
    return true;
}

} // namespace Toshi
