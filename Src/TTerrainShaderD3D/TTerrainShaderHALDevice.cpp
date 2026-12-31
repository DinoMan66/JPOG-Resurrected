// TTerrainShaderHAL: what the device can do, and the calls that go to it.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TNewDelete.h"
#include "TTerrainInterface.h"
#include "TVertexFactoryResourceInterface.h"
#include "TVertexPoolResourceInterface.h"
#include "TIndexPoolResourceInterface.h"
#include "TIndexFactoryResourceInterface.h"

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

// Shaders and pools start unset (-1 or 0); the light colours, the droplet and sky sizes and the scattering
// values get the defaults the game starts with.
TTerrainShaderHAL::TTerrainShaderHAL()
    : m_unk64(0xFFFFFFFF), m_unk68(0xFFFFFFFF), m_unk6C(0xFFFFFFFF), m_dwVertexShader(0xFFFFFFFF), m_unk74(0xFFFFFFFF),
      m_unk78(0xFFFFFFFF), m_dwPixelShader(0xFFFFFFFF), m_unk80(0xFFFFFFFF), m_unk84(0xFFFFFFFF), m_unk88(0xFFFFFFFF),
      m_oOrderTable(this, 1000, 5000), m_pSkyVertexBuffer(0), m_pWaterIndexBuffer(0), m_pSkyIndexBuffer(0), m_pLowEndTerrainTexture(0), m_unk208(0),
      m_unk20C(0), m_iLowEndSkyFormat(1), m_oLightColour(125.0f / 255.0f, 135.0f / 255.0f, 125.0f / 255.0f),
      m_oSecondLightColour(120.0f / 255.0f, 130.0f / 255.0f, 130.0f / 255.0f), m_fGrassModulateScale(1.0f), m_pNormalMapQuad(0),
      m_pRenderTarget(0), m_pDepthStencilSurface(0), m_unk334(0), m_pTerrainTexture(0), m_unk33C(0), m_unk35C(0xFFFFFFFF),
      m_unk360(0xFFFFFFFF), m_unk364(0xFFFFFFFF), m_unk368(0xFFFFFFFF), m_unk36C(0xFFFFFFFF), m_unk564(20), m_unk568(20),
      m_unk56C(80.0f), m_unk570(145.0f), m_unk59C(24), m_unk5A0(40), m_unk5A4(0.5f), m_unk5A8(0.5f), m_unk5AC(0.0f),
      m_unk5B0(1.0f / 30.0f), m_unk5B4(29.999998f), m_uiFogColour(0xFF60C0FF), m_unk5BC(0.0f), m_unk5C0(1.0f)
{
    m_apWaterVertexBuffers[0] = 0;
    m_apWaterVertexBuffers[1] = 0;
    m_unk370 = 1;
    m_unk374 = 1;
    m_iSkyBlendTo = 0;
    m_iSkyBlendFrom = 0;
    m_fSkyBlend = 0.0f;
    int i;
    for (i = 0; i < 4; i++)
    {
        m_apUnkD8[i] = 0;
        for (int j = 0; j < 4; j++)
        {
            for (int k = 0; k < 4; k++)
            {
                m_apUnkE8[i][j][k] = 0;
            }
        }
    }
    for (i = 0; i < 32; i++)
    {
        m_apLowEndWaterTextures[i] = 0;
    }
    for (i = 0; i < 5; i++)
    {
        m_apEnvMapTextures[i] = 0;
        m_apEnvMapSurfaces[i] = 0;
    }
    for (i = 0; i < 4; i++)
    {
        m_apUnk1F4[i] = 0;
    }
    for (i = 0; i < 5; i++)
    {
        m_apSkyTextures[i] = 0;
    }
    m_unk34C = 0;
    m_unk358 = 1;
    m_unk348 = 2;
    m_pDropletTexture = 0;
    m_pNoiseTexture = 0;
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
}

TTerrainShaderHAL::~TTerrainShaderHAL()
{
}

// Two textures at once, and one of them multiplied by the other
bool TTerrainShaderHAL::IsCapableTerrainDetailPass()
{
    D3DCAPS8 caps;
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    if (device != 0) {
        GetRenderer();      // the result is not used in the original either
        device->GetDeviceCaps(&caps);
    } else {
        IDirect3D8* direct3D = GetRenderer()->GetD3DInterface();
        if (direct3D == 0) {
            return false;
        }
        direct3D->GetDeviceCaps(0, D3DDEVTYPE_HAL, &caps);
    }
    if (caps.MaxSimultaneousTextures < 2 || !(caps.TextureOpCaps & 8)) {
        return false;
    }
    return true;
}

// Four textures at once and shaders of version 1.1
bool TTerrainShaderHAL::IsCapableHighEndWater()
{
    D3DCAPS8 caps;
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    if (device != 0) {
        GetRenderer();      // the result is not used in the original either
        device->GetDeviceCaps(&caps);
    } else {
        IDirect3D8* direct3D = GetRenderer()->GetD3DInterface();
        if (direct3D == 0) {
            return false;
        }
        direct3D->GetDeviceCaps(0, D3DDEVTYPE_HAL, &caps);
    }
    if (caps.MaxSimultaneousTextures < 4 || (unsigned short)caps.VertexShaderVersion < 0x101U
        || (unsigned short)caps.PixelShaderVersion < 0x101U) {
        return false;
    }
    return true;
}

bool TTerrainShaderHAL::OnLostDevice()
{
    if (m_pTerrain != 0) {
        m_pTerrain->OnLostDevice();
    }
    DestroyShaders();
    DestroyTerrainTextureRenderTargets();
    if (m_pRenderTarget != 0) {
        SAFE_RELEASE_CLEAR(m_pRenderTarget);
    }
    if (m_pDepthStencilSurface != 0) {
        SAFE_RELEASE_CLEAR(m_pDepthStencilSurface);
    }
    return true;
}

void TTerrainShaderHAL::DestroyTerrainTextureRenderTargets()
{
    if (IsHighEndTerrain()) {
        DestroyTextureRenderTargets();
    }
    if (m_unk33C != 0) {
        SAFE_RELEASE(m_unk33C);
        m_unk33C = 0;
    }
    if (m_pTerrainTexture != 0) {
        SAFE_RELEASE(m_pTerrainTexture);
        m_pTerrainTexture = 0;
    }
    if (m_pLowEndTerrainTexture != 0) {
        SAFE_RELEASE(m_pLowEndTerrainTexture);
        m_pLowEndTerrainTexture = 0;
    }
    SAFE_RELEASE_CLEAR(m_unk208);
    SAFE_RELEASE_CLEAR(m_unk20C);
}

// 16 bit colours; the components of the vector go from 0 to 1
unsigned short TTerrainShaderHAL::ConvertToR5G6B5(const TVector3& colour)
{
    return (unsigned short)(((unsigned int)(colour.x * 31.5f) << 11) | ((unsigned int)(colour.y * 63.5f) << 5)
        | (unsigned int)(colour.z * 31.5f));
}

unsigned short TTerrainShaderHAL::ConvertToA1R5G5B5(const TVector3& colour)
{
    return (unsigned short)(((unsigned int)(colour.x * 31.5f) << 10) | ((unsigned int)(colour.y * 31.5f) << 5)
        | (unsigned int)(colour.z * 31.5f));
}

unsigned short TTerrainShaderHAL::ConvertToA4R4G4B4(const TVector3& colour)
{
    return (unsigned short)(((unsigned int)(colour.x * 15.5f) << 8) | ((unsigned int)(colour.y * 15.5f) << 4)
        | (unsigned int)(colour.z * 15.5f));
}

void TTerrainShaderHAL::AddNoise(float x, float y, float z)
{
    m_oNoise.Add(TVector3(x, y, z));
}

void TTerrainShaderHAL::AddDroplet(float x, float y, float z)
{
    m_oDroplets.Add(TVector3(x, y, z));
}

// The parts of the vertex and index pools that the mesh draws from
bool TTerrainMeshHAL::Allocate()
{
    m_unk58 = m_pVertexFactory->CreatePool((unsigned short)m_unk4C, m_unk44);
    m_unk5C = static_cast<TIndexFactoryResourceInterface*>(TResource::GetRenderer()->GetSystemResource((TRenderInterface::SYSRESOURCES)6))->CreatePool(m_unk50, m_unk44);
    return true;
}

// The packets that wait for the environment map
extern bool g_1004af10;                         // the environment map is being drawn
extern unsigned int g_1014c1e0;                 // how many packets wait
extern TRenderPacket* g_1014b0e0[];

void TTerrainShaderHAL::RenderEnvMap()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    g_1004af10 = true;
    unsigned long cullMode;
    device->GetRenderState(D3DRS_CULLMODE, &cullMode);
    device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
    device->SetRenderTarget(m_apEnvMapSurfaces[m_unk354], m_unk334);
    device->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xFF7287A0, 1.0f, 0);
    for (unsigned int i = 0; i < g_1014c1e0; i++) {
        Render(g_1014b0e0[i]);
    }
    g_1014c1e0 = 0;
    g_1004af10 = false;
    device->SetRenderState(D3DRS_CULLMODE, cullMode);
    device->SetRenderTarget(m_pRenderTarget, m_pDepthStencilSurface);
}

void TTerrainShaderHAL::DestroyShaders()
{
    if (IsHighEndTerrain()) {
        DelVertexShader(&m_unk64);
        DelVertexShader(&m_dwVertexShader);
        DelVertexShader(&m_unk78);
        DelPixelShader(&m_unk6C);
        DelPixelShader(&m_dwPixelShader);
        DelPixelShader(&m_unk80);
        DelPixelShader(&m_unk88);
    }
    if (IsHighEndWater()) {
        DelVertexShader(&m_unk74);
        DelPixelShader(&m_unk84);
        DelPixelShader(&m_unk68);
        DelVertexShader(&m_unk35C);
        DelPixelShader(&m_unk360);
        DelPixelShader(&m_unk368);
        DelPixelShader(&m_unk36C);
        DelPixelShader(&m_unk364);
    }
}

} // namespace Toshi
