// TSkinShaderHAL: what the device can do, and the materials (TU-split rule, MATCHING_NOTES).
#include "TNewDelete.h"
#include "TSkinShaderD3D.h"
#include "TRenderD3DInterface.h"
#include "TRenderAdapter.h"
#include "TTextureResource.h"
#include "TCString.h"

namespace Toshi {

void TSkinShaderHAL::EnableHighEndSkinning(bool enable)
{
    if (IsCapableHighEndSkinning()) {
        m_bHighEndSkinning = enable;
    } else {
        m_bHighEndSkinning = false;
    }
    if (IsCapableScattering()) {
        m_bLightScattering = enable;
    } else {
        m_bLightScattering = false;
    }
}

// Transform and lighting in hardware and vertex shaders of version 1.1
bool TSkinShaderHAL::IsCapableHighEndSkinning()
{
    D3DCAPS8 caps;
    TRenderD3DInterface* renderer = (TRenderD3DInterface*)m_pRenderer;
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
    if ((unsigned short)caps.VertexShaderVersion < 0x101U || !(caps.DevCaps & 0x10000)) {
        return false;
    }
    return true;
}

// Pixel shaders of version 1.1 on top of high end skinning
bool TSkinShaderHAL::IsCapableScattering()
{
    D3DCAPS8 caps;
    TRenderD3DInterface* renderer = (TRenderD3DInterface*)m_pRenderer;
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
    if ((unsigned short)caps.PixelShaderVersion < 0x101U) {
        return false;
    }
    return IsCapableHighEndSkinning();
}

void TSkinShaderHAL::SetLightScattering(bool enable)
{
    if (!IsCapableScattering()) {
        m_bLightScattering = false;
    } else {
        m_bLightScattering = enable;
    }
}

// An alpha blended material gets a second material
TSkinMaterial* TSkinShaderHAL::CreateMaterial(const char* name)
{
    Validate();
    TSkinMaterialHAL* material = (TSkinMaterialHAL*)m_pRenderer->CreateResource(&TSkinMaterialHAL::m_sClass, name, this);
    material->SetShader(this);
    m_oOrderTable.RegisterMaterial(material);
    if (m_bAlphaBlendMaterial == true) {
        material->m_pAlphaMaterial = (TSkinMaterialHAL*)m_pRenderer->CreateResource(&TSkinMaterialHAL::m_sClass, 0, this);
        material->m_pAlphaMaterial->SetShader(this);
        m_oOrderTable.RegisterMaterial(material->m_pAlphaMaterial);
        material->m_pAlphaMaterial->vf12(1);
    }
    return material;
}

// The Radeon 8500 gets a narrower range
void TSkinShaderHAL::GetBlendMinMax()
{
    const TCString& driver = m_pRenderer->GetCurrentDevice()->GetMode()->GetAdapter()->GetDriverDescription();
    if (driver.CompareNoCase("RADEON 8500 / RADEON 8500LE", -1) == 0) {
        m_fBlendMin = 0.005f;
        m_fBlendMax = 0.99995f;
    }
}

void TSkinMaterialHAL::PostRender()
{
    IDirect3DDevice8* device = ((TRenderD3DInterface*)m_pRenderer)->GetD3DDevice();
    device->SetRenderState(0x8D, 1);
    device->SetTexture(0, 0);
    device->SetRenderState(0x18, 0x80);
    static_cast<TSkinShaderHAL*>(m_pShader)->SetCurAlphaRef(0x80);
    if (m_uiFlags & 1) {
        if (static_cast<TSkinShaderHAL*>(m_pShader)->IsEnableRenderEnvMap() == true) {
            device->SetRenderState(0x16, 3);
        } else {
            device->SetRenderState(0x16, 2);
        }
    }
}

// The alpha material draws the same textures
void TSkinMaterialHAL::InitAlphaMaterial()
{
    if (m_pAlphaMaterial != 0) {
        m_pAlphaMaterial->SetNumTextures(GetNumTextures());
        for (unsigned int i = 0; i < GetNumTextures(); i++) {
            m_pAlphaMaterial->m_apTextures[i] = m_apTextures[i];
        }
        m_pAlphaMaterial->SetFlags(GetFlags() | 2);
    }
}

} // namespace Toshi
