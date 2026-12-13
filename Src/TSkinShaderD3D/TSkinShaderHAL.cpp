// Skin shader, Direct3D version: class functions and accessors.
#include "TSkinShaderD3D.h"
#include "TNewDelete.h"

namespace Toshi {

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSkinMaterialHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSkinMeshHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TSkinShaderHAL)

TSkinShaderHAL* TSkinMaterialHAL::GetShader()
{
    return static_cast<TSkinShaderHAL*>(m_pShader);
}

TRenderD3DInterface* TSkinMaterialHAL::GetRenderer() const
{
    return (TRenderD3DInterface*)m_pRenderer;
}

TSkinMaterialHAL* TSkinMeshHAL::GetMaterial()
{
    return static_cast<TSkinMaterialHAL*>(m_pMaterial);
}

TSkinShaderHAL* TSkinMeshHAL::GetShader()
{
    return static_cast<TSkinShaderHAL*>(m_pShader);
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
    return stage0 | (stage1 << 8) | (stage2 << 16) | (stage3 << 24);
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
    return 1.0f / (1.0f + x + 0.5f * x * x);
}

unsigned long TSkinShaderHAL::GetPixelShaderHandle()
{
    return m_dwPixelShader;
}

void TSkinShaderHAL::SetCurAlphaRef(unsigned long alphaRef)
{
    m_dwCurAlphaRef = alphaRef;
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
