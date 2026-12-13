// Grass material, mesh and shader: accessors.
#include "TTerrainShaderD3D.h"

namespace Toshi {

TGrassShaderHAL* TGrassMaterialHAL::GetShader()
{
    return static_cast<TGrassShaderHAL*>(m_pShader);
}

TRenderD3DInterface* TGrassMaterialHAL::GetRenderer() const
{
    return (TRenderD3DInterface*)m_pRenderer;
}

IDirect3DVertexBuffer8* TGrassMeshHAL::GetDynamicVertexBuffer()
{
    return m_pDynamicVertexBuffer;
}

TVector3& TGrassMeshHAL::GetAverageWorldspaceCentre()
{
    return m_oAverageWorldspaceCentre;
}

TGrassMaterialHAL* TGrassMeshHAL::GetMaterial()
{
    return static_cast<TGrassMaterialHAL*>(m_pMaterial);
}

TGrassShaderHAL* TGrassMeshHAL::GetShader()
{
    return static_cast<TGrassShaderHAL*>(m_pShader);
}

bool TGrassShaderHAL::OnResetDevice()
{
    Validate();
    return true;
}

bool TGrassShaderHAL::OnLostDevice()
{
    Invalidate();
    return true;
}

unsigned long TGrassShaderHAL::GetVertexShaderHandle()
{
    Validate();
    return m_dwVertexShader;
}

bool TGrassShaderHAL::IsGrass()
{
    return m_bGrass;
}

float TGrassShaderHAL::GetAlphaFar()
{
    return m_fAlphaFar;
}

float TGrassShaderHAL::GetAlphaNear()
{
    return m_fAlphaNear;
}

float TGrassShaderHAL::GetReflectance()
{
    return ms_fReflectance;
}

float TGrassShaderHAL::GetHG()
{
    return ms_fHG;
}

float TGrassShaderHAL::GetInscatteringMult()
{
    return ms_fInscatteringMult;
}

float TGrassShaderHAL::GetBetaMieMult()
{
    return ms_fBetaMieMult;
}

float TGrassShaderHAL::GetBetaRayMult()
{
    return ms_fBetaRayMult;
}

float TGrassShaderHAL::GetSunIntensity()
{
    return ms_fSunIntensity;
}

float TGrassShaderHAL::GetSunTheta()
{
    return ms_fSunTheta;
}

void TGrassShaderHAL::SetReflectance(float reflectance)
{
    ms_fReflectance = reflectance;
}

TVector2* TGrassShaderHAL::GetType1CentreArray()
{
    return m_pType1Centres;
}

unsigned long TGrassShaderHAL::GetPixelShaderHandle()
{
    return m_dwPixelShader;
}

bool TGrassShaderHAL::HighEndGrassStatus()
{
    return m_bHighEndGrass;
}

bool TGrassShaderHAL::IsLightScattering()
{
    return m_bLightScattering;
}

TOrderTable* TGrassShaderHAL::GetOrderTable()
{
    return &m_oOrderTable;
}

void __stdcall TGrassMaterialHAL::DeinitialiseStatic()
{
}

void __stdcall TGrassMaterialHAL::InitialiseStatic()
{
}

TClass& TGrassMaterialHAL::GetClass() const
{
    return m_sClass;
}

void __stdcall TGrassMeshHAL::DeinitialiseStatic()
{
}

void __stdcall TGrassMeshHAL::InitialiseStatic()
{
}

TClass& TGrassMeshHAL::GetClass() const
{
    return m_sClass;
}

void __stdcall TGrassShaderHAL::DeinitialiseStatic()
{
}

void __stdcall TGrassShaderHAL::InitialiseStatic()
{
}

TClass& TGrassShaderHAL::GetClass() const
{
    return m_sClass;
}

} // namespace Toshi
