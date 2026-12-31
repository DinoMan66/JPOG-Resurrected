// TGrassShaderHAL: what the device can do, and the shaders on it.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TNewDelete.h"
#include "TTerrainInterface.h"
#include "TTextureResourceHAL.h"
#include "TVertexFactoryResourceInterface.h"

namespace Toshi {

void TGrassShaderHAL::OnDestroy()
{
    DestroyMeshType1();
    if (m_pGrassTexture != 0) {
        m_pGrassTexture->DestroyResource();
        m_pGrassTexture = 0;
    }
    if (m_pVertexFactory != 0) {
        m_pVertexFactory->DestroyResource();
        m_pVertexFactory = 0;
    }
    m_pTerrain = 0;
    TResource::OnDestroy();
}

void TGrassShaderHAL::Invalidate()
{
    if (IsValid() != true) {
        return;
    }
    if (m_bHighEndGrass == true) {
        TRenderD3DInterface* renderer = static_cast<TRenderD3DInterface*>(m_pRenderer);
        renderer->GetD3DDevice()->DeleteVertexShader(m_dwVertexShader);
        m_dwVertexShader = 0xFFFFFFFF;
        renderer->GetD3DDevice()->DeletePixelShader(m_dwPixelShader);
        m_dwPixelShader = 0xFFFFFFFF;
    }
    InvalidateMeshType1();
    TResource::Invalidate();
}

void TGrassShaderHAL::EnableGrass(bool enable)
{
    if (IsCapableGrass(0)) {
        m_bGrass = enable;
    } else {
        m_bGrass = false;
    }
}

// Vertex and pixel shaders of version 1.1
bool TGrassShaderHAL::HighEndGrassCapable()
{
    D3DCAPS8 caps;
    TRenderD3DInterface* renderer = static_cast<TRenderD3DInterface*>(m_pRenderer);
    if (renderer->GetD3DDevice() != 0) {
        renderer->GetD3DDevice()->GetDeviceCaps(&caps);
    } else {
        if (renderer->GetD3DInterface() == 0) {
            return false;
        }
        renderer->GetD3DInterface()->GetDeviceCaps(0, D3DDEVTYPE_HAL, &caps);
    }
    if ((unsigned short)caps.VertexShaderVersion < 0x101U || (unsigned short)caps.PixelShaderVersion < 0x101U) {
        return false;
    }
    return true;
}

TObject* __stdcall TGrassShaderHAL::CreateObjectInPlace(void* memory)
{
    return new (memory) TGrassShaderHAL;
}

TObject* __stdcall TGrassShaderHAL::CreateObject()
{
    return new TGrassShaderHAL;
}

// The terrain shader has the last word; without one, that of the terrain is asked
bool TGrassShaderHAL::IsCapableGrass(TTerrainShader* terrainShader)
{
    D3DCAPS8 caps;
    if (terrainShader != 0 || (m_pTerrain != 0 && (terrainShader = m_pTerrain->GetTerrainShader()) != 0)) {
        if (!terrainShader->IsCapableGrass()) {
            return false;
        }
        TRenderD3DInterface* renderer = static_cast<TRenderD3DInterface*>(m_pRenderer);
        IDirect3DDevice8* device = renderer->GetD3DDevice();
        if (device != 0) {
            device->GetDeviceCaps(&caps);
        } else {
            IDirect3D8* direct3D = renderer->GetD3DInterface();
            if (direct3D == 0) {
                return false;
            }
            direct3D->GetDeviceCaps(0, D3DDEVTYPE_HAL, &caps);
        }
        if (caps.MaxSimultaneousTextures < 2 || !(caps.TextureOpCaps & 8)) {
            return false;
        }
    }
    return true;
}

void TGrassMaterialHAL::PostRender()
{
    IDirect3DDevice8* device = static_cast<TRenderD3DInterface*>(m_pRenderer)->GetD3DDevice();
    device->SetTexture(0, 0);
    device->SetTexture(1, 0);
    if (m_uiFlags & 1) {
        device->SetRenderState(D3DRS_CULLMODE, 2);
    }
    device->SetRenderState(D3DRS_CULLMODE, 2);
    device->SetRenderState(D3DRS_SPECULARENABLE, 0);
    device->SetRenderState(D3DRS_FOGENABLE, 0);
}

// The high end grass needs only one blade of each kind in the buffer
bool TGrassMeshHAL::Allocate()
{
    if (m_pDynamicVertexBuffer == 0) {
        IDirect3DDevice8* device = static_cast<TRenderD3DInterface*>(TResource::GetRenderer())->GetD3DDevice();
        if (device != 0) {
            unsigned int length = static_cast<TGrassShaderHAL*>(m_pShader)->HighEndGrassStatus() == true ? 0x1000 : 0x7000;
            long result = device->CreateVertexBuffer(length, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, 0, 0, (void**)&m_pDynamicVertexBuffer);
            TRenderD3DInterface::TD3DAssert(result, "Unable to create a grass vertex buffer!");
            if (result < 0) {
                return false;
            }
        }
    }
    return true;
}

// The byte code of the high end shaders
extern const unsigned long g_10049400[];        // vertex shader
extern const unsigned long g_100495e0[];        // pixel shader

bool TGrassShaderHAL::Validate()
{
    if (!IsValid()) {
        if (m_bHighEndGrass == true) {
            TRenderD3DInterface* renderer = static_cast<TRenderD3DInterface*>(m_pRenderer);
            IDirect3DDevice8* device = renderer->GetD3DDevice();
            if (device == 0) {
                return false;
            }
            unsigned long usage;
            if (renderer->GetCurrentDevice()->SupportsHardwareTransfomations() == true) {
                usage = 0;
            } else {
                usage = 0x10;           // D3DUSAGE_SOFTWAREPROCESSING
            }
            long result = device->CreateVertexShader(SHADERDECL, g_10049400, &m_dwVertexShader, usage);
            TRenderD3DInterface::TD3DAssert(result, "Failure to create the vertex shader!");
            if (result < 0) {
                return false;
            }
            result = renderer->GetD3DDevice()->CreatePixelShader(g_100495e0, &m_dwPixelShader);
            TRenderD3DInterface::TD3DAssert(result, "Failure to create the pixel shader!");
            if (result < 0) {
                return false;
            }
        }
        ValidateMeshType1();
        return TResource::Validate();
    }
    return true;
}

void TGrassMaterialHAL::PreRender()
{
    IDirect3DDevice8* device = static_cast<TRenderD3DInterface*>(m_pRenderer)->GetD3DDevice();
    TTextureResourceHAL* texture = static_cast<TTextureResourceHAL*>(m_apTextures[0]);
    if (texture != 0) {
        texture->Validate();
        if (texture->GetD3DTexture() != 0) {
            device->SetTexture(0, texture->GetD3DTexture());
        }
    }
    TTerrainShaderHAL* terrainShader = static_cast<TTerrainShaderHAL*>(static_cast<TGrassShader*>(m_pShader)->f100119a0()->GetTerrainShader());
    IDirect3DTexture8* terrainTexture = terrainShader->GetTerrainTexture();
    if (terrainTexture != 0) {
        device->SetTexture(1, terrainTexture);
    }
    if (m_uiFlags & 1) {
        device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    }
    device->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTEXF_LINEAR);
    device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    device->SetRenderState(D3DRS_SPECULARENABLE, 0);
    device->SetTextureStageState(0, D3DTSS_MIPMAPLODBIAS, 0);
    device->SetTextureStageState(1, D3DTSS_MIPMAPLODBIAS, 0);
}

} // namespace Toshi
