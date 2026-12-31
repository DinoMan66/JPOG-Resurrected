// Skin shader, Direct3D version: class functions and accessors.
#define TSKINSHADERD3D_EXPORTS
#include "TSkinShaderD3D.h"
#include "TTextureResourceHAL.h"
#include "TNewDelete.h"
#include "TRegMaterial.h"
#include "TRenderAdapter.h"
#include "TRenderD3DInterface.h"
#include "TRenderInterface.h"

namespace Toshi {

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSkinMaterialHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSkinMeshHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSkinShaderHAL)

TSkinMaterialHAL::TSkinMaterialHAL()
{
    m_pAlphaMaterial = 0;
}

TSkinMaterialHAL::~TSkinMaterialHAL()
{
    if (m_pRegMaterial != 0)
    {
        m_pRegMaterial->GetOrderTable()->DeregisterMaterial(m_pRegMaterial);
    }
    if (m_pAlphaMaterial != 0)
    {
        m_pAlphaMaterial->DestroyResource();
    }
}

TSkinMeshHAL::TSkinMeshHAL()
{
}

TSkinMesh* TSkinShaderHAL::CreateMesh(const char* name)
{
    Validate();
    TSkinMeshHAL* mesh = (TSkinMeshHAL*)m_pRenderer->CreateResource(&TSkinMeshHAL::m_sClass, name, this);
    mesh->SetShader(this);
    return mesh;
}

TSkinMeshHAL::~TSkinMeshHAL()
{
}

TSkinMaterialHAL* TSkinMeshHAL::GetMaterial()
{
    return static_cast<TSkinMaterialHAL*>(m_pMaterial);
}

TSkinShaderHAL* TSkinMeshHAL::GetShader()
{
    return static_cast<TSkinShaderHAL*>(m_pShader);
}

void TSkinMaterialHAL::PreRender()
{
    IDirect3DDevice8* device = GetRenderer()->GetD3DDevice();
    TTextureResourceHAL* texture = static_cast<TTextureResourceHAL*>(m_apTextures[0]);
    if (texture != 0)
    {
        texture->Validate();
        if (texture->GetD3DTexture() != 0)
        {
            device->SetTexture(0, texture->GetD3DTexture());
            TTextureResourceHAL* second = static_cast<TTextureResourceHAL*>(m_apTextures[1]);
            if (second != 0)
            {
                second->Validate();
                device->SetTexture(1, second->GetD3DTexture());
                device->SetTextureStageState(1, D3DTSS_MIPFILTER, 2);
                device->SetTexture(1, second->GetD3DTexture());
                device->SetTextureStageState(1, D3DTSS_MIPFILTER, 2);
            }
            device->SetTextureStageState(0, D3DTSS_MIPFILTER, 2);
        }
    }
    else
    {
        device->SetTexture(0, 0);
    }
    if (m_uiFlags & 1)
    {
        device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    }
    if (m_uiFlags & 2)
    {
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(24), 1);         // ALPHAREF
        GetShader()->SetCurAlphaRef(1);
    }
    else
    {
        device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(24), 0x80);      // ALPHAREF
        GetShader()->SetCurAlphaRef(0x80);
    }
    device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(141), 0);            // COLORVERTEX
}

unsigned long TSkinShaderHAL::GetVertexShaderHandle()
{
    Validate();
    return m_dwVertexShader;
}

bool TSkinShaderHAL::OnResetDevice()
{
    Validate();
    return true;
}

bool TSkinShaderHAL::OnLostDevice()
{
    Invalidate();
    return true;
}

void TSkinShaderHAL::SetTextureAlphasDirect(unsigned int textureAlphas)
{
    m_uiTextureAlphas = textureAlphas;
}

unsigned int TSkinShaderHAL::SetTextureStages(int stage0, int stage1, int stage2, int stage3)
{
    m_uiTextureStages = stage0 | (stage1 << 8) | (stage2 << 16) | (stage3 << 24);
    return m_uiTextureStages;
}

void TSkinShaderHAL::EnableRenderEnvMap(bool enable)
{
    m_bRenderEnvMap = enable;
}

void TSkinShaderHAL::OnDestroy()
{
    TResource::OnDestroy();
}

void TSkinShaderHAL::SetAlphaBlendMaterial(bool enable)
{
    m_bAlphaBlendMaterial = enable;
}

bool TSkinShaderHAL::IsHighEndSkinning()
{
    return m_bHighEndSkinning;
}

float TSkinShaderHAL::GetReflectance()
{
    return ms_fReflectance;
}

float TSkinShaderHAL::GetHG()
{
    return ms_fHG;
}

float TSkinShaderHAL::GetInscatteringMult()
{
    return ms_fInscatteringMult;
}

float TSkinShaderHAL::GetBetaMieMult()
{
    return ms_fBetaMieMult;
}

float TSkinShaderHAL::GetBetaRayMult()
{
    return ms_fBetaRayMult;
}

float TSkinShaderHAL::GetSunIntensity()
{
    return ms_fSunIntensity;
}

float TSkinShaderHAL::GetSunTheta()
{
    return ms_fSunTheta;
}

void TSkinShaderHAL::SetReflectance(float value)
{
    ms_fReflectance = value;
}

void TSkinShaderHAL::SetHG(float value)
{
    ms_oAtmosphere.SetAtmHGg(value);
}

void TSkinShaderHAL::SetInscatteringMult(float value)
{
    ms_oAtmosphere.SetAtmInscatteringMult(value);
}

void TSkinShaderHAL::SetBetaMieMult(float value)
{
    ms_oAtmosphere.SetAtmBetaMieMult(value);
}

void TSkinShaderHAL::SetBetaRayMult(float value)
{
    ms_oAtmosphere.SetAtmBetaRayMult(value);
}

void TSkinShaderHAL::SetSunIntensity(float value)
{
    ms_oSun.SetIntensity(value);
}

void TSkinShaderHAL::SetSunTheta(float value)
{
    ms_oSun.SetTheta(value);
}

bool TSkinShaderHAL::Create()
{
    return TResource::Create();
}

float TSkinShaderHAL::QuickExp(float x)
{
    return 1.0f / (1.0f + x * x * 0.5f + x);
}

unsigned long TSkinShaderHAL::GetPixelShaderHandle()
{
    return m_dwPixelShader;
}

bool TSkinShaderHAL::IsEnableRenderEnvMap()
{
    return m_bRenderEnvMap;
}

TOrderTable* TSkinShaderHAL::GetOrderTable()
{
    return &m_oOrderTable;
}

bool TSkinShaderHAL::IsAlphaBlendMaterial()
{
    return m_bAlphaBlendMaterial;
}

bool TSkinShaderHAL::IsLightScattering()
{
    return m_bLightScattering;
}


} // namespace Toshi
