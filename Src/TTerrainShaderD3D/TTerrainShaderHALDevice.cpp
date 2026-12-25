// TTerrainShaderHAL: what the device can do, and the calls that go to it.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TNewDelete.h"
#include "TTerrainInterface.h"

namespace Toshi {

TRenderD3DInterface* TTerrainShaderHAL::GetRenderer() const
{
    return static_cast<TRenderD3DInterface*>(m_pRenderer);
}

unsigned int TTerrainShaderHAL::GetNumRendPackets()
{
    return GetOrderTable()->GetNumRendPackets();
}

TTerrainMaterial* TTerrainShaderHAL::CreateMaterial(const char* name)
{
    Validate();
    TTerrainMaterialHAL* material = static_cast<TTerrainMaterialHAL*>(GetRenderer()->CreateResource(&TTerrainMaterialHAL::m_sClass, name, this));
    material->SetShader(this);
    GetOrderTable()->RegisterMaterial(material);
    return material;
}

TTerrainMesh* TTerrainShaderHAL::CreateMesh(const char* name)
{
    Validate();
    TTerrainMeshHAL* mesh = static_cast<TTerrainMeshHAL*>(GetRenderer()->CreateResource(TClass::Find("TTerrainMeshHAL", 0), name, this));
    mesh->SetShader(this);
    return mesh;
}

void TTerrainShaderHAL::ClearEnvMap(unsigned int colour)
{
    if (IsHighEndWater() && m_apEnvMapSurfaces[m_unk354]) {
        IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
        device->SetRenderTarget(m_apEnvMapSurfaces[m_unk354], 0);
        device->Clear(0, 0, 1, colour, 1.0f, 0);
        m_uiEnvMapColour = colour;
    }
}

void TTerrainShaderHAL::SetSkySize(unsigned int sizeX, unsigned int sizeZ, float scaleX, float scaleZ)
{
    m_unk564 = sizeX;
    m_unk568 = sizeZ;
    m_unk56C = scaleX;
    m_unk570 = scaleZ;
    InitSkyMesh(m_unk564, m_unk568, m_unk56C, m_unk570, IsHighEndTerrain(), m_unk55C, m_unk560);
}

void TTerrainShaderHAL::SetWaterSize(unsigned int sizeX, unsigned int sizeZ, float scaleX, float scaleZ)
{
    m_unk59C = sizeX;
    m_unk5A0 = sizeZ;
    m_unk5A4 = scaleX;
    m_unk5A8 = scaleZ;
    CreateWaterMesh(IsHighEndWater());
}

// Mirrored and clamped textures where the device has them, repeated ones otherwise
bool TTerrainShaderHAL::GetTexAddrCaps()
{
    D3DCAPS8 caps;
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    if (device == 0) {
        return false;
    }
    device->GetDeviceCaps(&caps);
    if (caps.TextureAddressCaps & 2) {
        m_unk370 = D3DTADDRESS_MIRROR;
    } else if (caps.TextureAddressCaps & 4) {
        m_unk370 = D3DTADDRESS_BORDER;
    } else {
        m_unk370 = D3DTADDRESS_WRAP;
    }
    if (caps.TextureAddressCaps & 4) {
        m_unk374 = D3DTADDRESS_BORDER;
    } else {
        m_unk374 = D3DTADDRESS_WRAP;
    }
    return true;
}

// Volume textures, four textures at once and shaders of version 1.1
bool TTerrainShaderHAL::IsCapableHighEndTerrain()
{
    D3DCAPS8 caps;
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    if (device != 0) {
        device->GetDeviceCaps(&caps);
    } else {
        IDirect3D8* direct3D = GetRenderer()->GetD3DInterface();
        if (direct3D == 0) {
            return false;
        }
        direct3D->GetDeviceCaps(0, D3DDEVTYPE_HAL, &caps);
    }
    if (!(caps.TextureCaps & 0x2000) || caps.MaxVolumeExtent < 8 || caps.MaxSimultaneousTextures < 4
        || (unsigned short)caps.VertexShaderVersion < 0x101U || (unsigned short)caps.PixelShaderVersion < 0x101U) {
        return false;
    }
    return true;
}

bool TTerrainShaderHAL::OnResetDevice()
{
    if (m_pTerrain != 0) {
        m_pTerrain->OnResetDevice();
    }
    if (IsValid()) {
        IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
        if (m_pRenderTarget == 0) {
            device->GetRenderTarget(&m_pRenderTarget);
        }
        if (m_pDepthStencilSurface == 0) {
            device->GetDepthStencilSurface(&m_pDepthStencilSurface);
        }
        CreateShaders();
        CreateTerrainTextureRenderTargets();
        ClearEnvMap(m_uiEnvMapColour);
        device->SetRenderTarget(m_pRenderTarget, m_pDepthStencilSurface);
    }
    return true;
}

void TTerrainShaderHAL::DelVertexShader(unsigned long* shader)
{
    if (*shader != 0xFFFFFFFF) {
        GetRenderer()->GetD3DDevice()->DeleteVertexShader(*shader);
        *shader = 0xFFFFFFFF;
    }
}

void TTerrainShaderHAL::DelPixelShader(unsigned long* shader)
{
    if (*shader != 0xFFFFFFFF) {
        GetRenderer()->GetD3DDevice()->DeletePixelShader(*shader);
        *shader = 0xFFFFFFFF;
    }
}

void TTerrainShaderHAL::SetOffsets(int type)
{
    GetRenderer()->GetD3DDevice()->SetVertexShaderConstant(60, m_aafOffsets[type], 4);
}

bool TTerrainShaderHAL::IsCapableGrass()
{
    if (!IsHighEndTerrain()) {
        return m_bLowEndGrass;
    }
    return true;
}

void TTerrainShaderHAL::EnableHighEndWater(bool enable)
{
    if (IsCapableHighEndWater()) {
        m_bHighEndWater = enable;
    } else {
        m_bHighEndWater = false;
    }
}

void TTerrainShaderHAL::EnableTerrainDetailPass(bool enable)
{
    if (IsCapableTerrainDetailPass()) {
        m_bTerrainDetailPass = enable;
    } else {
        m_bTerrainDetailPass = false;
    }
}

void TTerrainShaderHAL::EnableHighEndTerrain(bool enable)
{
    if (IsCapableHighEndTerrain()) {
        m_bHighEndTerrain = enable;
    } else {
        m_bHighEndTerrain = false;
    }
}

IDirect3DTexture8* TTerrainShaderHAL::GetTerrainTexture()
{
    if (!IsHighEndTerrain()) {
        return m_pLowEndTerrainTexture;
    }
    return m_pTerrainTexture;
}

TObject* __stdcall TTerrainShaderHAL::CreateObjectInPlace(void* memory)
{
    return new (memory) TTerrainShaderHAL;
}

TObject* __stdcall TTerrainShaderHAL::CreateObject()
{
    return new TTerrainShaderHAL;
}

void TTerrainMaterialHAL::PostRender()
{
    static_cast<TRenderD3DInterface*>(m_pRenderer)->GetD3DDevice()->SetTexture(0, 0);
}

void TTerrainMeshHAL::Deallocate()
{
    if (m_unk58 != 0) {
        GetRenderer()->DestroyResource(m_unk58);
        m_unk58 = 0;
    }
    if (m_unk5C != 0) {
        GetRenderer()->DestroyResource(m_unk5C);
        m_unk5C = 0;
    }
    m_unk44 = 0;
    m_unk4C = 0;
    m_unk50 = 0;
}

// The Radeon 8500 gets a narrower range
void TTerrainShaderHAL::GetBlendMinMax()
{
    const TCString& driver = GetRenderer()->GetCurrentDevice()->GetMode()->GetAdapter()->GetDriverDescription();
    if (driver.CompareNoCase("RADEON 8500 / RADEON 8500LE", -1) == 0) {
        m_unk5BC = 0.005f;
        m_unk5C0 = 0.99995f;
    }
}

} // namespace Toshi
