// TTerrainShaderHAL: making everything that lives in the graphics card.
#define TTERRAINSHADERD3D_EXPORTS
#include <string.h>
#include "TTerrainShaderD3D.h"
#include "TCString.h"
#include "d3dx8min.h"

namespace Toshi {

enum { NUM_LODS = 4, NUM_SIDES = 4 };                                               // names: guess

extern const unsigned short g_10049380[NUM_LODS];                                   // indices of a whole mesh for each LOD
extern const unsigned short g_100440c0[NUM_LODS][994];                              // the triangle strips of the whole meshes
extern const unsigned short g_100489c0[NUM_LODS][NUM_LODS][NUM_SIDES];              // indices of a quarter: the LOD, the LOD next to it, the side

// The triangle strips of the quarters, for each LOD and each LOD next to it that is not finer
extern const unsigned short g_100461c0[NUM_SIDES][283];
extern const unsigned short g_10046aa0[NUM_SIDES][265];
extern const unsigned short g_10047300[NUM_SIDES][243];
extern const unsigned short g_10047aa0[NUM_SIDES][258];
extern const unsigned short g_100482c0[NUM_SIDES][69];
extern const unsigned short g_10048500[NUM_SIDES][57];
extern const unsigned short g_100486e0[NUM_SIDES][53];
extern const unsigned short g_100488a0[NUM_SIDES][21];
extern const unsigned short g_10048960[NUM_SIDES][12];
extern const unsigned short g_10049360[NUM_SIDES][4];

// The byte code of the shaders
extern const unsigned long g_100422c0[];
extern const unsigned long g_10042b00[];
extern const unsigned long g_10042c60[];
extern const unsigned long g_10042dc0[];
extern const unsigned long g_10043000[];
extern const unsigned long g_100430c0[];
extern const unsigned long g_10043600[];
extern const unsigned long g_10043be0[];
extern const unsigned long g_10043ca0[];
extern const unsigned long g_10043ee0[];

extern IDirect3DTexture8* g_1004af40[16];                                           // the pictures "mask16_0" to "mask16_15"

bool TTerrainShaderHAL::Validate()
{
    if (IsValid()) {
        return true;
    }
    TRenderD3DInterface* renderer = GetRenderer();
    GetBlendMinMax();
    if (renderer->GetCurrentDevice() == 0) {
        return false;
    }
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    device->GetRenderTarget(&m_pRenderTarget);
    device->GetDepthStencilSurface(&m_pDepthStencilSurface);

    // the index buffers
    HRESULT result;
    unsigned int lod;
    unsigned int neighbour;
    unsigned int side;
    for (lod = 0; lod < NUM_LODS; lod++) {
        if (m_apUnkD8[lod] != 0) {
            m_apUnkD8[lod]->Release();
        }
        m_apUnkD8[lod] = 0;
        result = renderer->GetD3DDevice()->CreateIndexBuffer(g_10049380[lod] * 2, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED,
                                                            (void**)&m_apUnkD8[lod]);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create an index buffer for the terrain static data!");
        if (result < 0) {
            return false;
        }
        for (neighbour = lod; neighbour < NUM_LODS; neighbour++) {
            for (side = 0; side < NUM_SIDES; side++) {
                if (m_apUnkE8[lod][neighbour][side] != 0) {
                    m_apUnkE8[lod][neighbour][side]->Release();
                }
                m_apUnkE8[lod][neighbour][side] = 0;
                result = renderer->GetD3DDevice()->CreateIndexBuffer(g_100489c0[lod][neighbour][side] * 2, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16,
                                                                    D3DPOOL_MANAGED, (void**)&m_apUnkE8[lod][neighbour][side]);
                TRenderD3DInterface::TD3DAssert(result, "Failure to create an index buffer for the terrain static data!");
                if (result < 0) {
                    return false;
                }
            }
        }
    }
    const unsigned short* source;
    for (lod = 0; lod < NUM_LODS; lod++) {
        unsigned int numIndices = g_10049380[lod];
        unsigned char* indices;
        result = m_apUnkD8[lod]->Lock(0, 0, &indices, 0);
        TRenderD3DInterface::TD3DAssert(result, "Failure to lock IB for filling with static stream data!");
        if (result < 0) {
            return false;
        }
        memcpy(indices, g_100440c0[lod], numIndices * 2);
        result = m_apUnkD8[lod]->Unlock();
        TRenderD3DInterface::TD3DAssert(result, "Failure to unlock IB after filling with static stream data!");
        if (result < 0) {
            return false;
        }
        for (neighbour = lod; neighbour < NUM_LODS; neighbour++) {
            for (side = 0; side < NUM_SIDES; side++) {
                switch (lod) {
                case 0:
                    switch (neighbour) {
                    case 0:
                        source = g_100461c0[side];
                        break;
                    case 1:
                        source = g_10046aa0[side];
                        break;
                    case 2:
                        source = g_10047300[side];
                        break;
                    case 3:
                        source = g_10047aa0[side];
                        break;
                    }
                    break;
                case 1:
                    switch (neighbour) {
                    case 1:
                        source = g_100482c0[side];
                        break;
                    case 2:
                        source = g_10048500[side];
                        break;
                    case 3:
                        source = g_100486e0[side];
                        break;
                    }
                    break;
                case 2:
                    switch (neighbour) {
                    case 2:
                        source = g_100488a0[side];
                        break;
                    case 3:
                        source = g_10048960[side];
                        break;
                    }
                    break;
                case 3:
                    switch (neighbour) {
                    case 3:
                        source = g_10049360[side];
                        break;
                    }
                    break;
                }
                unsigned int numQuarterIndices = g_100489c0[lod][neighbour][side];
                unsigned char* quarterIndices;
                result = m_apUnkE8[lod][neighbour][side]->Lock(0, 0, &quarterIndices, 0);
                TRenderD3DInterface::TD3DAssert(result, "Failure to lock IB for filling with static stream data!");
                if (result < 0) {
                    return false;
                }
                memcpy(quarterIndices, source, numQuarterIndices * 2);
                result = m_apUnkE8[lod][neighbour][side]->Unlock();
                TRenderD3DInterface::TD3DAssert(result, "Failure to unlock IB after filling with static stream data!");
                if (result < 0) {
                    return false;
                }
            }
        }
    }

    // the shaders and textures of the terrain and the sky
    if (IsHighEndTerrain()) {
        result = renderer->GetD3DDevice()->CreateVertexShader(SHADERDECL, g_100422c0, &m_dwVertexShader, 0);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create the vertex shader!");
        if (result < 0) {
            return false;
        }
        result = renderer->GetD3DDevice()->CreatePixelShader(g_10042b00, &m_dwPixelShader);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create the pixel shader!");
        if (result < 0) {
            return false;
        }
        result = renderer->GetD3DDevice()->CreatePixelShader(g_10042c60, &m_unk80);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create the pixel shader!");
        if (result < 0) {
            return false;
        }
        result = renderer->GetD3DDevice()->CreateVertexShader(SHADERDECL, g_10043ca0, &m_unk64, 0);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create the terrain texture vertex shader!");
        if (result < 0) {
            return false;
        }
        result = renderer->GetD3DDevice()->CreatePixelShader(g_10043ee0, &m_unk6C);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create the terrain texture pixel shader!");
        if (result < 0) {
            return false;
        }
        LoadVolumeTextures();
        for (unsigned int i = 0; i < 16; i++) {
            TCString fileName;
            fileName.Format(".\\Data\\Terrain\\mask16_%d.dds", i);
            D3DXCreateTextureFromFileA(GetRenderer()->GetD3DDevice(), fileName.GetString(0), &g_1004af40[i]);
        }
        result = renderer->GetD3DDevice()->CreateVertexShader(SKYSHADERDECL, g_10043600, &m_unk78, 0);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create the vertex shader!");
        if (result < 0) {
            return false;
        }
        result = renderer->GetD3DDevice()->CreatePixelShader(g_10043be0, &m_unk88);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create the water pixel shader!");
        if (result < 0) {
            return false;
        }
        InitSkyMesh(m_unk564, m_unk568, m_unk56C, m_unk570, IsHighEndTerrain(), m_unk55C, m_unk560);
        CreateTerrainTextureRenderTargets();
    } else {
        // vertex formats take the place of the vertex shaders
        if (!IsTerrainDetailPass()) {
            m_dwVertexShader = D3DFVF_XYZ | D3DFVF_TEX1;
            m_dwPixelShader = 0;
            m_unk80 = 0;
            m_unk64 = D3DFVF_XYZ | D3DFVF_TEX1;
            m_unk6C = 0;
            m_unk78 = D3DFVF_XYZ | D3DFVF_TEX1;
            m_unk88 = 0;
        } else {
            m_dwVertexShader = D3DFVF_XYZ | D3DFVF_TEX2;
            m_dwPixelShader = 0;
            m_unk80 = 0;
            m_unk64 = D3DFVF_XYZ | D3DFVF_TEX2;
            m_unk6C = 0;
            m_unk78 = D3DFVF_XYZ | D3DFVF_TEX1;
            m_unk88 = 0;
        }
        CreateLowEndTextures_TerrainSky();
        InitSkyMesh(m_unk564, m_unk568, m_unk56C, m_unk570, IsHighEndTerrain(), m_unk55C, m_unk560);
    }
    GetTexAddrCaps();

    // the water; without the render targets for its waves it falls back to the simple one
    if (IsHighEndWater()) {
        result = renderer->GetD3DDevice()->CreateVertexShader(WATERSHADERDECL, g_100430c0, &m_unk74, 0);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create the vertex shader!");
        if (result < 0) {
            return false;
        }
        result = renderer->GetD3DDevice()->CreatePixelShader(g_10042dc0, &m_unk84);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create the water pixel shader!");
        if (result < 0) {
            return false;
        }
        result = renderer->GetD3DDevice()->CreatePixelShader(g_10043000, &m_unk68);
        TRenderD3DInterface::TD3DAssert(result, "Failure to create the terrain texture pixel shader!");
        if (result < 0) {
            return false;
        }
        if (GenerateNormalInit(256, 256) == true) {
            CreateWaterMesh(true);
        } else {
            EnableHighEndWater(false);
            CreateLowEndTextures_Water();
            CreateWaterMesh(false);
        }
    } else {
        CreateLowEndTextures_Water();
        CreateWaterMesh(false);
    }
    return TResource::Validate();
}

} // namespace Toshi
