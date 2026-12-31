// TTerrainShaderHAL::RenderToTexture: the picture of one terrain section, for the terrain that is drawn far away. The high end terrain lets the
// graphics card draw it; the low end terrain mixes it here, point by point, into one large texture.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include <stdio.h>
#include "D3DLockedRect.h"
#include "TCString.h"
#include "TIndexBlockResource.h"
#include "TIndexPoolResource.h"
#include "TMath.h"
#include "TRenderD3DInterface.h"
#include "TVertexBlockResource.h"
#include "TVertexPoolResource.h"

namespace Toshi {

enum { NUM_LODS = 4 };
enum { NUM_GROUND_TEXTURES = 16, GROUND_TEXTURE_SIZE = 128, SECTION_SIZE = 16 };        // names: guess

extern const unsigned short g_10049380[NUM_LODS];                   // indices of a whole mesh for each LOD
extern const unsigned short g_10049388[NUM_LODS];                   // and its highest vertex
extern IDirect3DTexture8* g_1004af40[16];
extern TVector2 g_1004aef8;                                         // three directions, as in Flush
extern TVector2 g_1004af00;
extern TVector2 g_1004af08;

extern int g_10042200;                                              // the ground textures are not loaded yet
extern unsigned int g_1004afc0[NUM_GROUND_TEXTURES][GROUND_TEXTURE_SIZE * GROUND_TEXTURE_SIZE];     // 8 of rock, then 8 of grass
extern TVector3 g_1004aec8;                                         // the light and the ambient light
extern TVector3 g_1004aed4;
extern int g_1004aee0;                                              // the same from 0 to 255: ambient light and light of the three colours
extern int g_1004aee4;
extern int g_1004aee8;
extern int g_1004aeec;
extern int g_1004aef0;
extern int g_1004aef4;

// Eight points of two textures of the ground, mixed by the fractions of u, v and the texture. The second one also gives the part of the grass.
unsigned int f10003460(unsigned int point1, unsigned int point2, unsigned int point3, unsigned int point4, unsigned int point5, unsigned int point6,
                       unsigned int point7, unsigned int point8, float u, float v, float texture);
unsigned int f10003800(unsigned int point1, unsigned int point2, unsigned int point3, unsigned int point4, unsigned int point5, unsigned int point6,
                       unsigned int point7, unsigned int point8, float u, float v, float texture, float grass, float& blend);
// The mixed colour in the light, in the formats 565, 1555 and 4444
unsigned int f10002af0(unsigned int rock, unsigned int grass, float blend, int light, int scale, int alpha);
unsigned int f10002980(unsigned int rock, unsigned int grass, float blend, int light, int scale, int alpha);
unsigned int f10002c40(unsigned int rock, unsigned int grass, float blend, int light, int scale, int alpha);

// Sets two vertex shader constants, a direction and the one at right angles to it, as in Flush
static inline void SetDirectionConstants(IDirect3DDevice8* device, unsigned long index, TVector4* constants, const TVector2& direction)
{
    constants[0].Set(direction.x, direction.y, 0.0f, 0.0f);
    constants[1].Set(direction.y, -direction.x, 0.0f, 0.0f);
    device->SetVertexShaderConstant(index, constants, 2);
}

// grassMask has a bit for each quarter of the section that has real grass, where the picture is transparent; the three arrays have 17 x 17 points
void TTerrainShaderHAL::RenderToTexture(TTerrainMesh* mesh, unsigned int grassMask, unsigned char* strata, unsigned char* grasses,
                                        unsigned char* lights)
{
    if (!IsHighEndTerrain()) {
        if (g_10042200) {
            g_10042200 = 0;
            TCString fileName;
            for (unsigned int i = 0; i < NUM_GROUND_TEXTURES; i++) {
                fileName.Format(".\\Data\\Terrain\\%sbase_%d_128.raw", i < 8 ? "r" : "g", i & 7);
                FILE* file = fopen(fileName, "rb");
                if (file != 0) {
                    fread(g_1004afc0[i], sizeof(g_1004afc0[i]), 1, file);
                    fclose(file);
                }
            }
        }
        if (m_pLowEndTerrainTexture == 0) {
            return;
        }

        int scale = !IsTerrainDetailPass() ? 1 : 2;
        D3DLOCKED_RECT lockedRect;
        HRESULT result = m_pLowEndTerrainTexture->LockRect(0, &lockedRect, 0, 0);
        if (result < 0) {
            TRenderD3DInterface::TD3DAssert(result, "Failure to lock low end texture");
            return;
        }
        TVector3 position = mesh->GetPosition();
        g_1004aec8.Set(0.7f, 0.7f, 0.6f);
        g_1004aed4.Set(0.5f, 0.5f, 0.5f);
        g_1004aee4 = 179;
        g_1004aeec = 179;
        g_1004aef4 = 179;
        g_1004aee0 = 128;
        g_1004aee8 = 128;
        g_1004aef0 = 128;

        unsigned int point = 0;
        for (unsigned int z = 0; z < SECTION_SIZE; z++) {
            unsigned char quarterShift = z < 8 ? 0 : 2;
            for (unsigned int x = 0; x < SECTION_SIZE; x++) {
                float texture = strata[point] * (7.0f / 256.0f);
                float grass = grasses[point] * (1.0f / 255.0f);
                unsigned int layer = TMath::FloorToInt(texture);
                float layerFraction = texture - layer;
                unsigned int pixel = (unsigned int)(TMath::FloorToInt(x + position.x) * m_fLowEndTextureScale);
                pixel += (unsigned int)(TMath::FloorToInt(z + position.z) * m_fLowEndTextureScale) << m_iLowEndTextureShift;
                unsigned short* pixels = static_cast<unsigned short*>(lockedRect.pBits);

                // The rock and the grass lie in two directions, so that their patterns do not repeat together
                float worldX = x + position.x;
                float worldZ = z + position.z;
                float rockU = g_1004aef8.x * worldX + -g_1004aef8.y * worldZ;
                float rockV = g_1004aef8.y * worldX + g_1004aef8.x * worldZ;
                float grassU = g_1004af00.x * worldX + -g_1004af00.y * worldZ;
                float grassV = g_1004af00.y * worldX + g_1004af00.x * worldZ;
                rockU = (rockU - TMath::FloorToInt(rockU)) * GROUND_TEXTURE_SIZE;
                rockV = (rockV - TMath::FloorToInt(rockV)) * GROUND_TEXTURE_SIZE;
                grassU = (grassU - TMath::FloorToInt(grassU)) * GROUND_TEXTURE_SIZE;
                grassV = (grassV - TMath::FloorToInt(grassV)) * GROUND_TEXTURE_SIZE;
                unsigned int rockX0 = TMath::FloorToInt(rockU);
                unsigned int rockX1 = (rockX0 + 1) & (GROUND_TEXTURE_SIZE - 1);
                unsigned int rockZ0 = TMath::FloorToInt(rockV);
                unsigned int rockZ1 = (rockZ0 + 1) & (GROUND_TEXTURE_SIZE - 1);
                unsigned int grassX0 = TMath::FloorToInt(grassU);
                unsigned int grassX1 = (grassX0 + 1) & (GROUND_TEXTURE_SIZE - 1);
                unsigned int grassZ0 = TMath::FloorToInt(grassV);
                unsigned int grassZ1 = (grassZ0 + 1) & (GROUND_TEXTURE_SIZE - 1);
                rockU -= rockX0;
                rockV -= rockZ0;
                grassU -= grassX0;
                grassV -= grassZ0;
                unsigned int rock1 = g_1004afc0[layer][rockZ0 * GROUND_TEXTURE_SIZE + rockX0];
                unsigned int rock5 = g_1004afc0[layer + 1][rockZ0 * GROUND_TEXTURE_SIZE + rockX0];
                unsigned int rock3 = g_1004afc0[layer][rockZ1 * GROUND_TEXTURE_SIZE + rockX0];
                unsigned int rock7 = g_1004afc0[layer + 1][rockZ1 * GROUND_TEXTURE_SIZE + rockX0];
                unsigned int rock2 = g_1004afc0[layer][rockZ0 * GROUND_TEXTURE_SIZE + rockX1];
                unsigned int rock6 = g_1004afc0[layer + 1][rockZ0 * GROUND_TEXTURE_SIZE + rockX1];
                unsigned int rock4 = g_1004afc0[layer][rockZ1 * GROUND_TEXTURE_SIZE + rockX1];
                unsigned int rock8 = g_1004afc0[layer + 1][rockZ1 * GROUND_TEXTURE_SIZE + rockX1];
                unsigned int grass1 = g_1004afc0[layer + 8][grassZ0 * GROUND_TEXTURE_SIZE + grassX0];
                unsigned int grass5 = g_1004afc0[layer + 9][grassZ0 * GROUND_TEXTURE_SIZE + grassX0];
                unsigned int grass3 = g_1004afc0[layer + 8][grassZ1 * GROUND_TEXTURE_SIZE + grassX0];
                unsigned int grass7 = g_1004afc0[layer + 9][grassZ1 * GROUND_TEXTURE_SIZE + grassX0];
                unsigned int grass2 = g_1004afc0[layer + 8][grassZ0 * GROUND_TEXTURE_SIZE + grassX1];
                unsigned int grass6 = g_1004afc0[layer + 9][grassZ0 * GROUND_TEXTURE_SIZE + grassX1];
                unsigned int grass4 = g_1004afc0[layer + 8][grassZ1 * GROUND_TEXTURE_SIZE + grassX1];
                unsigned int grass8 = g_1004afc0[layer + 9][grassZ1 * GROUND_TEXTURE_SIZE + grassX1];

                int alpha = (((x < 8 ? 1 : 2) << quarterShift) & grassMask) ? 0 : 256;
                unsigned int rockColour = f10003460(rock1, rock2, rock3, rock4, rock5, rock6, rock7, rock8, rockU, rockV,
                                                      layerFraction);
                float blend;
                unsigned int grassColour = f10003800(grass1, grass2, grass3, grass4, grass5, grass6, grass7, grass8, grassU, grassV,
                                                     layerFraction, grass, blend);
                int light = lights[point];
                switch (m_iLowEndSkyFormat) {
                case 0:
                    pixels[pixel] = f10002af0(rockColour, grassColour, blend, light, scale, alpha);
                    break;
                case 1:
                    pixels[pixel] = f10002980(rockColour, grassColour, blend, light, scale, alpha);
                    break;
                case 2:
                    pixels[pixel] = f10002c40(rockColour, grassColour, blend, light, scale, alpha);
                    break;
                }
                point++;
            }
            point++;                        // the 17th point of the row belongs to the next section
        }
        m_pLowEndTerrainTexture->UnlockRect(0);
        return;
    }

    // From the 1024 units of the terrain to the whole target
    static TMatrix44 s_oTransform(1.0f / 512.0f, 0.0f, 0.0f, -1.0f,
                                  0.0f, 0.0f, -1.0f / 512.0f, 1.0f,
                                  0.0f, 0.0f, 0.0f, 0.5f,
                                  0.0f, 0.0f, 0.0f, 1.0f);
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    DWORD minFilter0;
    device->GetTextureStageState(0, D3DTSS_MINFILTER, &minFilter0);
    DWORD magFilter0;
    device->GetTextureStageState(0, D3DTSS_MAGFILTER, &magFilter0);
    DWORD mipFilter0;
    device->GetTextureStageState(0, D3DTSS_MIPFILTER, &mipFilter0);
    DWORD minFilter1;
    device->GetTextureStageState(1, D3DTSS_MINFILTER, &minFilter1);
    DWORD magFilter1;
    device->GetTextureStageState(1, D3DTSS_MAGFILTER, &magFilter1);
    DWORD mipFilter1;
    device->GetTextureStageState(1, D3DTSS_MIPFILTER, &mipFilter1);
    DWORD minFilter2;
    device->GetTextureStageState(2, D3DTSS_MINFILTER, &minFilter2);
    DWORD magFilter2;
    device->GetTextureStageState(2, D3DTSS_MAGFILTER, &magFilter2);
    DWORD mipFilter2;
    device->GetTextureStageState(2, D3DTSS_MIPFILTER, &mipFilter2);
    DWORD minFilter3;
    device->GetTextureStageState(3, D3DTSS_MINFILTER, &minFilter3);
    DWORD magFilter3;
    device->GetTextureStageState(3, D3DTSS_MAGFILTER, &magFilter3);
    DWORD mipFilter3;
    device->GetTextureStageState(3, D3DTSS_MIPFILTER, &mipFilter3);
    DWORD addressU0;
    device->GetTextureStageState(0, D3DTSS_ADDRESSU, &addressU0);
    DWORD addressV0;
    device->GetTextureStageState(0, D3DTSS_ADDRESSV, &addressV0);
    DWORD addressW0;
    device->GetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(25), &addressW0);
    DWORD addressU1;
    device->GetTextureStageState(1, D3DTSS_ADDRESSU, &addressU1);
    DWORD addressV1;
    device->GetTextureStageState(1, D3DTSS_ADDRESSV, &addressV1);
    DWORD addressW1;
    device->GetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(25), &addressW1);
    DWORD addressU2;
    device->GetTextureStageState(2, D3DTSS_ADDRESSU, &addressU2);
    DWORD addressV2;
    device->GetTextureStageState(2, D3DTSS_ADDRESSV, &addressV2);
    DWORD addressW2;
    device->GetTextureStageState(2, static_cast<D3DTEXTURESTAGESTATETYPE>(25), &addressW2);
    DWORD addressU3;
    device->GetTextureStageState(3, D3DTSS_ADDRESSU, &addressU3);
    DWORD addressV3;
    device->GetTextureStageState(3, D3DTSS_ADDRESSV, &addressV3);
    DWORD addressW3;
    device->GetTextureStageState(3, static_cast<D3DTEXTURESTAGESTATETYPE>(25), &addressW3);
    DWORD sourceBlend;
    device->GetRenderState(D3DRS_SRCBLEND, &sourceBlend);
    DWORD destinationBlend;
    device->GetRenderState(D3DRS_DESTBLEND, &destinationBlend);
    DWORD alphaFunction;
    device->GetRenderState(D3DRS_ALPHAFUNC, &alphaFunction);
    DWORD lighting;
    device->GetRenderState(D3DRS_LIGHTING, &lighting);
    DWORD colourVertex;
    device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(141), &colourVertex);
    DWORD cullMode;
    device->GetRenderState(D3DRS_CULLMODE, &cullMode);
    DWORD specular;
    device->GetRenderState(D3DRS_SPECULARENABLE, &specular);
    DWORD alphaBlend;
    device->GetRenderState(D3DRS_ALPHABLENDENABLE, &alphaBlend);
    DWORD depthWrite;
    device->GetRenderState(D3DRS_ZWRITEENABLE, &depthWrite);
    device->SetTextureStageState(0, D3DTSS_MINFILTER, 1);
    device->SetTextureStageState(0, D3DTSS_MAGFILTER, 1);
    device->SetTextureStageState(0, D3DTSS_MIPFILTER, 0);
    device->SetTextureStageState(1, D3DTSS_MINFILTER, 1);
    device->SetTextureStageState(1, D3DTSS_MAGFILTER, 1);
    device->SetTextureStageState(1, D3DTSS_MIPFILTER, 0);
    device->SetTextureStageState(2, D3DTSS_MINFILTER, 1);
    device->SetTextureStageState(2, D3DTSS_MAGFILTER, 1);
    device->SetTextureStageState(2, D3DTSS_MIPFILTER, 0);
    device->SetTextureStageState(3, D3DTSS_MINFILTER, 2);
    device->SetTextureStageState(3, D3DTSS_MAGFILTER, 2);
    device->SetTextureStageState(3, D3DTSS_MIPFILTER, 0);
    device->SetTextureStageState(0, D3DTSS_ADDRESSU, 1);
    device->SetTextureStageState(0, D3DTSS_ADDRESSV, 1);
    device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(25), 3);
    device->SetTextureStageState(1, D3DTSS_ADDRESSU, 1);
    device->SetTextureStageState(1, D3DTSS_ADDRESSV, 1);
    device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(25), 3);
    device->SetTextureStageState(2, D3DTSS_ADDRESSU, 1);
    device->SetTextureStageState(2, D3DTSS_ADDRESSV, 1);
    device->SetTextureStageState(2, static_cast<D3DTEXTURESTAGESTATETYPE>(25), 3);
    device->SetTextureStageState(3, D3DTSS_ADDRESSU, 3);
    device->SetTextureStageState(3, D3DTSS_ADDRESSV, 3);
    device->SetTextureStageState(3, static_cast<D3DTEXTURESTAGESTATETYPE>(25), 3);
    device->SetRenderState(D3DRS_SRCBLEND, 2);
    device->SetRenderState(D3DRS_DESTBLEND, 1);
    device->SetRenderState(D3DRS_ALPHAFUNC, 8);
    device->SetRenderState(D3DRS_LIGHTING, 1);
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(141), 1);
    device->SetRenderState(D3DRS_CULLMODE, 1);
    device->SetRenderState(D3DRS_SPECULARENABLE, 1);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
    device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
    GetRenderer()->GetD3DDevice()->SetVertexShader(m_unk64);
    GetRenderer()->GetD3DDevice()->SetPixelShader(m_unk6C);
    device->SetVertexShaderConstant(0, &s_oTransform, 4);

    TVertexBlockResource::HALBuffer vertices;
    TIndexBlockResource::HALBuffer indices;
    TVertexPoolResource* vertexPool = static_cast<TVertexPoolResource*>(mesh->GetVertexPool());
    TIndexPoolResource* indexPool = static_cast<TIndexPoolResource*>(mesh->GetIndexPool());
    vertexPool->GetHAL(&vertices);
    indexPool->GetHAL(&indices);
    device->SetStreamSource(0, vertices.m_apD3DBuffers[0], 4);
    device->SetStreamSource(1, m_apWaterVertexBuffers[0], 8);
    device->SetIndices(m_apUnkD8[0], 0);
    unsigned int maxVertex = g_10049388[0];
    unsigned int numTriangles = g_10049380[0] - 2;

    TVector4 constants[2];
    constants[0].Set(mesh->GetPosition().x, mesh->GetPosition().y, mesh->GetPosition().z, 0.0f);
    constants[0].y = 16.0f - constants[0].y;
    device->SetVertexShaderConstant(4, constants, 1);
    constants[0].y = -31.875f;
    device->SetVertexShaderConstant(5, constants, 1);
    constants[0].Set(1.0f, 1.0f, 1.0f, 0.0f);
    constants[1].Set(0.7f, 0.7f, 0.7f, 1.0f);
    device->SetVertexShaderConstant(6, constants, 2);
    SetDirectionConstants(device, 8, constants, g_1004aef8);
    SetDirectionConstants(device, 10, constants, g_1004af00);
    SetDirectionConstants(device, 12, constants, g_1004af08);
    constants[0].Set(0.0625f, 0.0f, 0.03125f, 0.0f);
    constants[1].Set(0.0f, -0.0625f, 1.03125f, 0.0f);
    device->SetVertexShaderConstant(14, constants, 2);
    device->SetTexture(0, m_apUnk1F4[0]);
    device->SetTexture(1, m_apUnk1F4[1]);
    device->SetTexture(2, m_apUnk1F4[2]);
    device->SetTexture(3, g_1004af40[grassMask]);

    IDirect3DSurface8* renderTarget;
    IDirect3DSurface8* depthStencil;
    device->GetRenderTarget(&renderTarget);
    device->GetDepthStencilSurface(&depthStencil);
    device->SetRenderTarget(m_unk33C, 0);
    device->DrawIndexedPrimitive(5, 0, maxVertex + 1, 0, numTriangles);
    device->SetRenderTarget(renderTarget, depthStencil);
    if (renderTarget != 0) {
        renderTarget->Release();
        renderTarget = 0;
    }
    if (depthStencil != 0) {
        depthStencil->Release();
        depthStencil = 0;
    }
    device->SetTextureStageState(0, D3DTSS_MINFILTER, minFilter0);
    device->SetTextureStageState(0, D3DTSS_MAGFILTER, magFilter0);
    device->SetTextureStageState(0, D3DTSS_MIPFILTER, mipFilter0);
    device->SetTextureStageState(1, D3DTSS_MINFILTER, minFilter1);
    device->SetTextureStageState(1, D3DTSS_MAGFILTER, magFilter1);
    device->SetTextureStageState(1, D3DTSS_MIPFILTER, mipFilter1);
    device->SetTextureStageState(2, D3DTSS_MINFILTER, minFilter2);
    device->SetTextureStageState(2, D3DTSS_MAGFILTER, magFilter2);
    device->SetTextureStageState(2, D3DTSS_MIPFILTER, mipFilter2);
    device->SetTextureStageState(3, D3DTSS_MINFILTER, minFilter3);
    device->SetTextureStageState(3, D3DTSS_MAGFILTER, magFilter3);
    device->SetTextureStageState(3, D3DTSS_MIPFILTER, mipFilter3);
    device->SetTextureStageState(0, D3DTSS_ADDRESSU, addressU0);
    device->SetTextureStageState(0, D3DTSS_ADDRESSV, addressV0);
    device->SetTextureStageState(0, static_cast<D3DTEXTURESTAGESTATETYPE>(25), addressW0);
    device->SetTextureStageState(1, D3DTSS_ADDRESSU, addressU1);
    device->SetTextureStageState(1, D3DTSS_ADDRESSV, addressV1);
    device->SetTextureStageState(1, static_cast<D3DTEXTURESTAGESTATETYPE>(25), addressW1);
    device->SetTextureStageState(2, D3DTSS_ADDRESSU, addressU2);
    device->SetTextureStageState(2, D3DTSS_ADDRESSV, addressV2);
    device->SetTextureStageState(2, static_cast<D3DTEXTURESTAGESTATETYPE>(25), addressW2);
    device->SetTextureStageState(3, D3DTSS_ADDRESSU, addressU3);
    device->SetTextureStageState(3, D3DTSS_ADDRESSV, addressV3);
    device->SetTextureStageState(3, static_cast<D3DTEXTURESTAGESTATETYPE>(25), addressW3);
    device->SetRenderState(D3DRS_SRCBLEND, sourceBlend);
    device->SetRenderState(D3DRS_DESTBLEND, destinationBlend);
    device->SetRenderState(D3DRS_ALPHAFUNC, alphaFunction);
    device->SetRenderState(D3DRS_LIGHTING, lighting);
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(141), colourVertex);
    device->SetRenderState(D3DRS_CULLMODE, cullMode);
    device->SetRenderState(D3DRS_SPECULARENABLE, specular);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, alphaBlend);
    device->SetRenderState(D3DRS_ZWRITEENABLE, depthWrite);
}

} // namespace Toshi
