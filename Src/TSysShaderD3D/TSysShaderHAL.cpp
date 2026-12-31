// System shader, Direct3D version: class functions and accessors.
#define TSYSSHADERD3D_EXPORTS
#include "TSysShaderD3D.h"
#include "TTextureResourceHAL.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TRenderD3DInterface.h"
#include "TRegMaterial.h"

namespace Toshi {

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSysMaterialHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSysMeshHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSysShaderHAL)

TSysShaderHAL::TSysShaderHAL()
    : m_dwVertexShader(0xFFFFFFFF),
      m_dwScatteringPixelShader(0xFFFFFFFF),
      m_dwScatteringVertexShader(0xFFFFFFFF),
      m_bHighEnd(true),
      m_bLightScattering(true),
      m_oOrderTable(this, 1000, 5000),
      m_pTerrainShader(0)
{
}

TSysShaderHAL::~TSysShaderHAL()
{
}

void TSysShaderHAL::Invalidate()
{
    if (IsValid() == true)
    {
        TRenderD3DInterface* renderer = (TRenderD3DInterface*)m_pRenderer;
        if (m_bHighEnd)
        {
            renderer->GetD3DDevice()->DeleteVertexShader(m_dwVertexShader);
            m_dwVertexShader = 0xFFFFFFFF;
            if (m_dwScatteringVertexShader != 0xFFFFFFFF)
            {
                renderer->GetD3DDevice()->DeleteVertexShader(m_dwScatteringVertexShader);
                m_dwScatteringVertexShader = 0xFFFFFFFF;
            }
            if (m_dwScatteringPixelShader != 0xFFFFFFFF)
            {
                renderer->GetD3DDevice()->DeletePixelShader(m_dwScatteringPixelShader);
                m_dwScatteringPixelShader = 0xFFFFFFFF;
            }
        }
        TResource::Invalidate();
    }
}

TSysMaterial* TSysShaderHAL::CreateMaterial(const char* name)
{
    Validate();
    TSysMaterialHAL* material = (TSysMaterialHAL*)m_pRenderer->CreateResource(&TSysMaterialHAL::m_sClass, name, this);
    material->SetShader(this);
    m_oOrderTable.RegisterMaterial(material);
    return material;
}

TRenderD3DInterface* TSysShaderHAL::GetRenderer() const
{
    return (TRenderD3DInterface*)m_pRenderer;
}

TSysMesh* TSysShaderHAL::CreateMesh(const char* name)
{
    Validate();
    TSysMeshHAL* mesh = (TSysMeshHAL*)m_pRenderer->CreateResource(&TSysMeshHAL::m_sClass, name, this);
    mesh->SetShader(this);
    return mesh;
}

void TSysShaderHAL::EnableHighEnd(bool enable)
{
    if (IsCapableHighEnd())
    {
        m_bHighEnd = enable;
    }
    else
    {
        m_bHighEnd = false;
    }
    if (IsCapableLightScattering())
    {
        m_bLightScattering = enable;
        return;
    }
    m_bLightScattering = false;
}

bool TSysShaderHAL::IsCapableHighEnd()
{
    D3DCAPS8 caps;
    TRenderD3DInterface* renderer = (TRenderD3DInterface*)m_pRenderer;
    if (renderer->GetD3DDevice() != 0)
    {
        renderer->GetD3DDevice()->GetDeviceCaps(&caps);
    }
    else
    {
        if (renderer->GetD3DInterface() == 0)
        {
            return false;
        }
        renderer->GetD3DInterface()->GetDeviceCaps(0, D3DDEVTYPE_HAL, &caps);
    }
    // vertex shader version 1.1 or later (major and minor in the low word)
    if ((unsigned short)caps.VertexShaderVersion < 0x101U)
    {
        return false;
    }
    return true;
}

bool TSysShaderHAL::IsCapableLightScattering()
{
    D3DCAPS8 caps;
    TRenderD3DInterface* renderer = (TRenderD3DInterface*)m_pRenderer;
    if (renderer->GetD3DDevice() != 0)
    {
        renderer->GetD3DDevice()->GetDeviceCaps(&caps);
    }
    else
    {
        if (renderer->GetD3DInterface() == 0)
        {
            return false;
        }
        renderer->GetD3DInterface()->GetDeviceCaps(0, D3DDEVTYPE_HAL, &caps);
    }
    // pixel shader version 1.1 or later (major and minor in the low word)
    if ((unsigned short)caps.PixelShaderVersion < 0x101U)
    {
        return false;
    }
    return true;
}

TSysMaterialHAL::TSysMaterialHAL()
{
    m_apTextures[0] = 0;
    m_apTextures[1] = 0;
    m_apTextures[2] = 0;
    m_apTextures[3] = 0;
}

TSysMaterialHAL::~TSysMaterialHAL()
{
    if (m_pRegMaterial != 0)
    {
        m_pRegMaterial->GetOrderTable()->DeregisterMaterial(m_pRegMaterial);
    }
}

// names of the blend modes: guess (from the factors they set)
enum BLENDMODE
{
    BLEND_ALPHA,            // the only one that writes the depth
    BLEND_ALPHA_NO_DEPTH,
    BLEND_MULTIPLY,
    BLEND_ADD
};

void TSysMaterialHAL::PreRender()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    TTextureResourceHAL* texture = static_cast<TTextureResourceHAL*>(m_apTextures[0]);
    if (texture != 0)
    {
        texture->Validate();
        if (texture->GetD3DTexture() != 0)
        {
            device->SetTexture(0, texture->GetD3DTexture());
            GetRenderer()->SetTextureAddressMode(0, texture->GetAddressMode());
        }
    }
    if (m_uiFlags & 1)
    {
        device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    }
    switch (m_iBlendMode)
    {
    case BLEND_ALPHA:
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        device->SetRenderState(D3DRS_ZWRITEENABLE, 1);
        break;
    case BLEND_MULTIPLY:
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
        device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
        break;
    case BLEND_ADD:
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
        device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
        break;
    case BLEND_ALPHA_NO_DEPTH:
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
        break;
    }
}

void TSysMaterialHAL::PostRender()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    device->SetTexture(0, 0);
    if (m_uiFlags & 1)
    {
        device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
    }
    GetRenderer()->SetTextureAddressMode(0, 0);
    device->SetTexture(0, 0);
    device->SetRenderState(D3DRS_ZWRITEENABLE, 1);
}

TSysMeshHAL::TSysMeshHAL()
{
    m_ulZBias = 0;
}

TSysMeshHAL::~TSysMeshHAL()
{
}

TSysShaderHAL* TSysMaterialHAL::GetShader()
{
    return static_cast<TSysShaderHAL*>(m_pShader);
}

unsigned long TSysMeshHAL::GetZBias()
{
    return m_ulZBias;
}

void TSysMeshHAL::SetZBias(int zBias)
{
    m_ulZBias = zBias;
}

TSysMaterialHAL* TSysMeshHAL::GetMaterial()
{
    return static_cast<TSysMaterialHAL*>(m_pMaterial);
}

TSysShaderHAL* TSysMeshHAL::GetShader()
{
    return static_cast<TSysShaderHAL*>(m_pShader);
}

bool TSysShaderHAL::OnResetDevice()
{
    Validate();
    return true;
}

bool TSysShaderHAL::OnLostDevice()
{
    Invalidate();
    return true;
}

unsigned long TSysShaderHAL::GetVertexShaderHandle()
{
    Validate();
    return m_dwVertexShader;
}

void TSysShaderHAL::OnDestroy()
{
    TResource::OnDestroy();
}

bool TSysShaderHAL::IsLightScattering()
{
    return m_bLightScattering;
}

TOrderTable* TSysShaderHAL::GetOrderTable()
{
    return &m_oOrderTable;
}

TTerrainShader* TSysShaderHAL::GetTerrainShader()
{
    if (m_pTerrainShader != 0)
    {
        return m_pTerrainShader;
    }
    m_pTerrainShader = (TTerrainShader*)m_pRenderer->FindOrphanedResource("SHTERRAIN", 0);
    return m_pTerrainShader;
}

void TSysShaderHAL::SetLightScattering(bool enable)
{
    if (!IsCapableLightScattering())
    {
        m_bLightScattering = false;
        return;
    }
    m_bLightScattering = enable;
}

bool TSysShaderHAL::Create()
{
    bool created = TSysShader::Create();
    Validate();
    return created;
}

} // namespace Toshi
