// TTerrainShaderHAL: what the high end water needs to compute its waves in the graphics card.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "d3dx8min.h"

namespace Toshi {

extern const unsigned long g_10048ac0[];        // the byte code of the shaders, as in CreateShaders
extern const unsigned long g_10048c00[];
extern const unsigned long g_10048d80[];
extern const unsigned long g_10048fc0[];
extern const unsigned long g_100491a0[];

enum { NEUTRAL_HEIGHT = 0x80808080 };           // name: guess, the colour that stands for still water

// A corner of the square that is drawn over the whole render target
struct NormalMapVertex
{
    D3DXVECTOR3 m_oPosition;
    D3DXVECTOR2 m_oTexCoord;
};

// Makes the render targets, shaders and constants for the water's normal map and fills the first targets with still water.
bool TTerrainShaderHAL::GenerateNormalInit(int width, int height)
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    if (!CreateTextureRenderTargets(width, height)) {
        return false;
    }
    D3DXCreateTextureFromFileA(device, ".\\Data\\Terrain\\Droplet.tga", &m_pDropletTexture);
    D3DXCreateTextureFromFileA(device, ".\\Data\\Terrain\\Noise.tga", &m_pNoiseTexture);

    m_unk3B1 = true;
    m_unk350 = 3;
    m_unk354 = 4;
    m_unk344 = 0;
    m_unk388 = 0.98f;
    m_unk38C = 0.17f;
    m_unk37C = 0.5f;
    m_unk378 = 0.5f;
    m_unk380 = 0.11f;
    m_unk384 = 0.53f;
    m_unk54C = 0.0f;
    m_unk550 = 0.0f;
    m_fDropletFreq = 0.0f;
    m_fWindY = 0.0f;
    m_fWindX = 0.0f;
    m_fDropletMinSize = 0.07f;
    m_fDropletMaxSize = 0.15f;
    m_unk3A4 = 0.175f;
    m_unk3A8 = 0.3f;
    m_unk3AC = 0.46f;

    if (FAILED(device->CreateVertexShader(BUMPVSHADERDECL, g_10048ac0, &m_unk35C, 0))) {
        return false;
    }
    if (FAILED(device->CreatePixelShader(g_10048c00, &m_unk360))) {
        return false;
    }
    if (FAILED(device->CreatePixelShader(g_10048d80, &m_unk368))) {
        return false;
    }
    if (FAILED(device->CreatePixelShader(g_10048fc0, &m_unk36C))) {
        return false;
    }
    if (FAILED(device->CreatePixelShader(g_100491a0, &m_unk364))) {
        return false;
    }
    m_unk3B4 = 0.0f;
    m_unk3B8 = 0.5f;
    m_unk3BC = 1.0f;
    m_unk3C0 = 2.0f;

    if (FAILED(device->CreateVertexBuffer(4 * sizeof(NormalMapVertex), D3DUSAGE_WRITEONLY, 0, D3DPOOL_MANAGED, (void**)&m_pNormalMapQuad))) {
        return false;
    }
    if (m_pNormalMapQuad != 0) {
        NormalMapVertex* vertex;
        if (FAILED(m_pNormalMapQuad->Lock(0, 4 * sizeof(NormalMapVertex), (unsigned char**)&vertex, 0))) {
            return false;
        }
        vertex->m_oPosition = D3DXVECTOR3(-1.0f, -1.0f, 0.0f);
        vertex->m_oTexCoord = D3DXVECTOR2(0.0f, 1.0f);
        vertex++;
        vertex->m_oPosition = D3DXVECTOR3(1.0f, -1.0f, 0.0f);
        vertex->m_oTexCoord = D3DXVECTOR2(1.0f, 1.0f);
        vertex++;
        vertex->m_oPosition = D3DXVECTOR3(1.0f, 1.0f, 0.0f);
        vertex->m_oTexCoord = D3DXVECTOR2(1.0f, 0.0f);
        vertex++;
        vertex->m_oPosition = D3DXVECTOR3(-1.0f, 1.0f, 0.0f);
        vertex->m_oTexCoord = D3DXVECTOR2(0.0f, 0.0f);
        vertex++;
        m_pNormalMapQuad->Unlock();
    }

    // the constants of the vertex shader: a camera that sees exactly the square
    D3DXVECTOR3 eye(0.0f, 0.0f, -5.0f);
    D3DXVECTOR3 at(0.0f, 0.0f, 0.0f);
    D3DXVECTOR3 up(0.0f, 1.0f, 0.0f);
    D3DXMATRIX view;
    D3DXMATRIX projection;
    D3DXMATRIX viewProjection;
    D3DXMATRIX scaling;
    D3DXMatrixLookAtLH(&view, &eye, &at, &up);
    D3DXMatrixOrthoLH(&projection, 4.0f, 4.0f, 0.2f, 20.0f);
    D3DXMatrixMultiply(&viewProjection, &view, &projection);
    D3DXMatrixScaling(&scaling, 2.0f, 2.0f, 1.0f);
    D3DXMATRIX* constants = reinterpret_cast<D3DXMATRIX*>(m_afUnk3C4);
    D3DXMatrixMultiply(constants, &scaling, &viewProjection);
    D3DXMatrixTranspose(constants, constants);

    m_unk554 = width;
    m_unk558 = height;
    CreateUVOffsets(width, height);
    m_unk34C = 0;
    m_unk340 = m_apEnvMapTextures[0];
    m_unk358 = 1;
    m_unk348 = 2;
    m_unk350 = 3;

    if (FAILED(device->SetRenderTarget(m_apEnvMapSurfaces[m_unk348], 0))) {
        return false;
    }
    if (FAILED(device->Clear(0, 0, D3DCLEAR_TARGET, NEUTRAL_HEIGHT, 1.0f, 0))) {
        return false;
    }
    if (FAILED(device->SetRenderTarget(m_apEnvMapSurfaces[m_unk34C], 0))) {
        return false;
    }
    if (FAILED(device->Clear(0, 0, D3DCLEAR_TARGET, NEUTRAL_HEIGHT, 1.0f, 0))) {
        return false;
    }
    if (FAILED(device->SetRenderTarget(m_apEnvMapSurfaces[m_unk354], 0))) {
        return false;
    }
    if (FAILED(device->Clear(0, 0, D3DCLEAR_TARGET, NEUTRAL_HEIGHT, 1.0f, 0))) {
        return false;
    }
    device->SetRenderTarget(m_pRenderTarget, m_pDepthStencilSurface);
    return true;
}

} // namespace Toshi
