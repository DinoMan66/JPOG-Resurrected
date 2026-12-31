// TTerrainShaderHAL: the textures and render targets, and giving them back.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "D3DLockedRect.h"
#include "TCString.h"

extern "C" HRESULT __stdcall D3DXCreateTextureFromFileA(IDirect3DDevice8* device, const char* fileName, IDirect3DTexture8** texture);

namespace Toshi {

template <class T> static inline void ReleaseInterface(T*& object)
{
    if (object != 0) {
        object->Release();
        object = 0;
    }
}

// The 32 pictures of the water, in the first format that the device accepts
bool TTerrainShaderHAL::CreateLowEndTextures_Water()
{
    TRenderD3DInterface* renderer = GetRenderer();
    GetLowEndTerrainCaps();
    TCString fileName;
    unsigned int i;
    for (i = 0; i < 32; i++) {
        if (m_apLowEndWaterTextures[i] != 0) {
            m_apLowEndWaterTextures[i]->Release();
            m_apLowEndWaterTextures[i] = 0;
        }
    }
    for (i = 0; i < 32; i++) {
        fileName.Format(".\\Data\\Terrain\\t_water%0.4d_1555.dds", i);
        if (FAILED(D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), fileName, &m_apLowEndWaterTextures[i]))) {
            for (unsigned int j = 0; j < 32; j++) {
                fileName.Format(".\\Data\\Terrain\\t_water%0.4d_565.dds", j);
                if (FAILED(D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), fileName, &m_apLowEndWaterTextures[j]))) {
                    for (unsigned int k = 0; k < 32; k++) {
                        fileName.Format(".\\Data\\Terrain\\t_water%0.4d_4444.dds", k);
                        if (FAILED(D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), fileName, &m_apLowEndWaterTextures[k]))) {
                            return false;
                        }
                    }
                }
            }
        }
    }
    return true;
}

// The terrain texture in the first format that the device accepts, and the pictures of the sky and the detail in the same one
bool TTerrainShaderHAL::CreateLowEndTextures_TerrainSky()
{
    TRenderD3DInterface* renderer = GetRenderer();
    GetLowEndTerrainCaps();
    HRESULT result;
    {
        // Not used; the original makes the string here and deletes it before the message below
        TCString fileName;
        if (m_pLowEndTerrainTexture != 0) {
            m_pLowEndTerrainTexture->Release();
            m_pLowEndTerrainTexture = 0;
        }
        if (m_unk208 != 0) {
            m_unk208->Release();
            m_unk208 = 0;
        }
        if (m_unk20C != 0) {
            m_unk20C->Release();
            m_unk20C = 0;
        }
        if (SUCCEEDED(renderer->GetD3DDevice()->CreateTexture(m_uiLowEndTextureSize, m_uiLowEndTextureSize, 1, 0, 25, D3DPOOL_MANAGED,
                                                                  &m_pLowEndTerrainTexture))) {     // A1R5G5B5
            m_bLowEndGrass = true;
            m_iLowEndSkyFormat = 1;
            result = D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), ".\\Data\\Terrain\\skycols1555.dds", &m_unk20C);
            if (IsTerrainDetailPass()) {
                result = D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), ".\\Data\\Terrain\\detail1555.dds", &m_unk208);
                if (FAILED(result)) {
                    EnableTerrainDetailPass(false);
                    result = 0;
                }
            }
        } else if (SUCCEEDED(renderer->GetD3DDevice()->CreateTexture(m_uiLowEndTextureSize, m_uiLowEndTextureSize, 1, 0, 26, D3DPOOL_MANAGED,
                                                                  &m_pLowEndTerrainTexture))) {     // A4R4G4B4
            m_bLowEndGrass = true;
            m_iLowEndSkyFormat = 2;
            result = D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), ".\\Data\\Terrain\\skycols4444.dds", &m_unk20C);
            if (IsTerrainDetailPass()) {
                result = D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), ".\\Data\\Terrain\\detail4444.dds", &m_unk208);
                if (FAILED(result)) {
                    EnableTerrainDetailPass(false);
                    result = 0;
                }
            }
        } else if (SUCCEEDED(renderer->GetD3DDevice()->CreateTexture(m_uiLowEndTextureSize, m_uiLowEndTextureSize, 1, 0, 23, D3DPOOL_MANAGED,
                                                                  &m_pLowEndTerrainTexture))) {     // R5G6B5
            m_bLowEndGrass = false;
            m_iLowEndSkyFormat = 0;
            result = D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), ".\\Data\\Terrain\\skycols565.dds", &m_unk20C);
            if (IsTerrainDetailPass()) {
                result = D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), ".\\Data\\Terrain\\detail565.dds", &m_unk208);
                if (FAILED(result)) {
                    EnableTerrainDetailPass(false);
                    result = 0;
                }
            }
        } else if (SUCCEEDED(renderer->GetD3DDevice()->CreateTexture(m_uiLowEndTextureSize, m_uiLowEndTextureSize, 1, 0, 24, D3DPOOL_MANAGED,
                                                                  &m_pLowEndTerrainTexture))) {     // X1R5G5B5
            m_bLowEndGrass = false;
            m_iLowEndSkyFormat = 1;
            result = D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), ".\\Data\\Terrain\\skycols1555.dds", &m_unk20C);
            if (IsTerrainDetailPass()) {
                result = D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), ".\\Data\\Terrain\\detail1555.dds", &m_unk208);
                if (FAILED(result)) {
                    EnableTerrainDetailPass(false);
                    result = 0;
                }
            }
        } else {     // X4R4G4B4
            result = renderer->GetD3DDevice()->CreateTexture(m_uiLowEndTextureSize, m_uiLowEndTextureSize, 1, 0, 30, D3DPOOL_MANAGED,
                                                                  &m_pLowEndTerrainTexture);
            if (SUCCEEDED(result)) {
                m_bLowEndGrass = false;
                m_iLowEndSkyFormat = 2;
                result = D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), ".\\Data\\Terrain\\skycols4444.dds", &m_unk20C);
                if (IsTerrainDetailPass()) {
                    result = D3DXCreateTextureFromFileA(renderer->GetD3DDevice(), ".\\Data\\Terrain\\detail4444.dds", &m_unk208);
                    if (FAILED(result)) {
                        EnableTerrainDetailPass(false);
                        result = 0;
                    }
                }
            }
        }
    }
    TRenderD3DInterface::TD3DAssert(result, "Failure to create low end textures");
    if (FAILED(result)) {
        return false;
    }
    return true;
}

bool TTerrainShaderHAL::CreateTerrainTextureRenderTargets()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    if (IsHighEndTerrain()) {
        IDirect3DSurface8* renderTarget;
        IDirect3DSurface8* depthStencil;
        device->GetRenderTarget(&renderTarget);
        device->GetDepthStencilSurface(&depthStencil);
        if (m_unk33C != 0) {
            ReleaseInterface(m_unk33C);
        }
        if (m_pTerrainTexture != 0) {
            ReleaseInterface(m_pTerrainTexture);
        }
        if (FAILED(device->CreateTexture(512, 512, 1, 1, 21, D3DPOOL_DEFAULT, &m_pTerrainTexture))) {     // A8R8G8B8
            return false;
        }
        if (FAILED(m_pTerrainTexture->GetSurfaceLevel(0, &m_unk33C))) {
            return false;
        }
        device->SetRenderTarget(m_unk33C, 0);
        device->Clear(0, 0, D3DCLEAR_TARGET, 0, 1.0f, 0);
        device->SetRenderTarget(renderTarget, depthStencil);
        if (renderTarget != 0) {
            renderTarget->Release();
        }
        if (depthStencil != 0) {
            depthStencil->Release();
        }
        CreateTextureRenderTargets(256, 256);
    } else {
        CreateLowEndTextures_TerrainSky();
        if (m_unk20C != 0) {
            D3DSURFACE_DESC description;
            if (m_unk20C->GetLevelDesc(0, &description) == 0) {
                // the four colours of the sky (SetLowEndSkyCols)
                D3DLOCKED_RECT locked;
                m_unk20C->LockRect(0, &locked, 0, 0);
                short* pixels = static_cast<short*>(locked.pBits);
                pixels[0] = m_unk594;
                pixels[1] = m_unk596;
                pixels[2] = m_unk598;
                pixels[3] = m_unk59A;
                m_unk20C->UnlockRect(0);
            }
        }
    }
    return true;
}

// Five textures to render into, with a depth buffer for all of them
bool TTerrainShaderHAL::CreateTextureRenderTargets(int width, int height)
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    IDirect3DSurface8* renderTarget;
    IDirect3DSurface8* depthStencil;
    device->GetRenderTarget(&renderTarget);
    device->GetDepthStencilSurface(&depthStencil);
    int i;
    for (i = 0; i < 5; i++) {
        if (m_apEnvMapSurfaces[i] != 0) {
            ReleaseInterface(m_apEnvMapSurfaces[i]);
        }
        if (m_apEnvMapTextures[i] != 0) {
            ReleaseInterface(m_apEnvMapTextures[i]);
        }
    }
    for (i = 0; i < 5; i++) {
        if (i == m_unk354) {
            if (FAILED(device->CreateTexture(width, height, 1, 1, 23, D3DPOOL_DEFAULT, &m_apEnvMapTextures[i]))) {     // R5G6B5
                ReleaseInterface(renderTarget);
                ReleaseInterface(depthStencil);
                return false;
            }
        } else {
            if (FAILED(device->CreateTexture(width, height, 1, 1, 21, D3DPOOL_DEFAULT, &m_apEnvMapTextures[i]))) {     // A8R8G8B8
                ReleaseInterface(renderTarget);
                ReleaseInterface(depthStencil);
                return false;
            }
        }
        if (FAILED(m_apEnvMapTextures[i]->GetSurfaceLevel(0, &m_apEnvMapSurfaces[i]))) {
            ReleaseInterface(renderTarget);
            ReleaseInterface(depthStencil);
            return false;
        }
        if (FAILED(device->SetRenderTarget(m_apEnvMapSurfaces[i], 0))) {
            ReleaseInterface(renderTarget);
            ReleaseInterface(depthStencil);
            return false;
        }
    }
    if (m_unk334 != 0) {
        ReleaseInterface(m_unk334);
    }
    if (FAILED(device->CreateDepthStencilSurface(width, height, 80, 0, &m_unk334))) {     // D16
        ReleaseInterface(renderTarget);
        ReleaseInterface(depthStencil);
        return false;
    }
    HRESULT result = device->SetRenderTarget(renderTarget, depthStencil);
    ReleaseInterface(renderTarget);
    ReleaseInterface(depthStencil);
    if (FAILED(result)) {
        return false;
    }
    return true;
}

void TTerrainShaderHAL::Invalidate()
{
    if (IsValid() == true) {
        GetRenderer();
        DestroyShaders();
        m_apWaterVertexBuffers[0]->Release();
        m_apWaterVertexBuffers[1]->Release();
        unsigned int i;
        for (i = 0; i < 4; i++) {
            if (m_apUnkD8[i] != 0) {
                m_apUnkD8[i]->Release();
            }
            m_apUnkD8[i] = 0;
            for (unsigned int j = i; j < 4; j++) {
                for (unsigned int k = 0; k < 4; k++) {
                    if (m_apUnkE8[i][j][k] != 0) {
                        m_apUnkE8[i][j][k]->Release();
                    }
                    m_apUnkE8[i][j][k] = 0;
                }
            }
        }
        if (m_pNormalMapQuad != 0) {
            m_pNormalMapQuad->Release();
            m_pNormalMapQuad = 0;
        }
        if (m_pRenderTarget != 0) {
            m_pRenderTarget->Release();
            m_pRenderTarget = 0;
        }
        if (m_pDepthStencilSurface != 0) {
            m_pDepthStencilSurface->Release();
            m_pDepthStencilSurface = 0;
        }
        if (m_unk334 != 0) {
            m_unk334->Release();
            m_unk334 = 0;
        }
        if (m_pTerrainTexture != 0) {
            m_pTerrainTexture->Release();
            m_pTerrainTexture = 0;
        }
        if (m_unk33C != 0) {
            m_unk33C->Release();
            m_unk33C = 0;
        }
        if (m_pDropletTexture != 0) {
            m_pDropletTexture->Release();
            m_pDropletTexture = 0;
        }
        if (m_pNoiseTexture != 0) {
            m_pNoiseTexture->Release();
            m_pNoiseTexture = 0;
        }
        for (i = 0; i < 5; i++) {
            if (m_apEnvMapSurfaces[i] != 0) {
                m_apEnvMapSurfaces[i]->Release();
                m_apEnvMapSurfaces[i] = 0;
            }
            if (m_apEnvMapTextures[i] != 0) {
                m_apEnvMapTextures[i]->Release();
                m_apEnvMapTextures[i] = 0;
            }
        }
        for (i = 0; i < 4; i++) {
            if (m_apUnk1F4[i] != 0) {
                m_apUnk1F4[i]->Release();
                m_apUnk1F4[i] = 0;
            }
        }
        for (i = 0; i < 32; i++) {
            if (m_apLowEndWaterTextures[i] != 0) {
                m_apLowEndWaterTextures[i]->Release();
                m_apLowEndWaterTextures[i] = 0;
            }
        }
        if (m_pLowEndTerrainTexture != 0) {
            m_pLowEndTerrainTexture->Release();
            m_pLowEndTerrainTexture = 0;
        }
        if (m_unk208 != 0) {
            m_unk208->Release();
            m_unk208 = 0;
        }
        if (m_unk20C != 0) {
            m_unk20C->Release();
            m_unk20C = 0;
        }
        m_apWaterVertexBuffers[0] = 0;
        TTerrainShader::Invalidate();
    }
}

} // namespace Toshi
