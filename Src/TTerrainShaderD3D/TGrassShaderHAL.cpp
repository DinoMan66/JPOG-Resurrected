// Grass material, mesh and shader: accessors.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TRegMaterial.h"

namespace Toshi {

TGrassMaterial* TGrassShaderHAL::CreateMaterial(const char* name)
{
    TGrassMaterialHAL* material = (TGrassMaterialHAL*)m_pRenderer->CreateResource(&TGrassMaterialHAL::m_sClass, name, this);
    material->SetShader(this);
    m_oOrderTable.RegisterMaterial(material);
    return material;
}

TGrassMesh* TGrassShaderHAL::CreateMesh(const char* name)
{
    TGrassMeshHAL* mesh = (TGrassMeshHAL*)m_pRenderer->CreateResource(&TGrassMeshHAL::m_sClass, name, this);
    mesh->SetShader(this);
    mesh->SetMaterial(m_unkAC);
    return mesh;
}

TGrassShaderHAL::~TGrassShaderHAL()
{
}

TGrassMaterialHAL::TGrassMaterialHAL()
{
    m_unk40 = 0;
    m_unk44 = 0;
}

TGrassMaterialHAL::~TGrassMaterialHAL()
{
    TRegMaterial* regMaterial = GetRegMaterial();
    if (regMaterial)
        regMaterial->GetOrderTable()->DeregisterMaterial(regMaterial);
}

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

void TGrassShaderHAL::SetAlphaFar(float alphaFar)
{
    m_fAlphaFar = alphaFar;
    m_unkD8 = alphaFar * alphaFar;
    m_unkDC = 1.0f / (alphaFar - m_fAlphaNear);
}

void TGrassShaderHAL::SetAlphaNear(float alphaNear)
{
    m_fAlphaNear = alphaNear;
    m_unkD4 = alphaNear * alphaNear;
    m_unkDC = 1.0f / (m_fAlphaFar - alphaNear);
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

TAtmosphere TGrassShaderHAL::ms_oAtmosphere;
TSun TGrassShaderHAL::ms_oSun;

void TGrassShaderHAL::SetHG(float g)
{
    ms_oAtmosphere.SetAtmHGg(g);
}

void TGrassShaderHAL::SetInscatteringMult(float multiplier)
{
    ms_oAtmosphere.SetAtmInscatteringMult(multiplier);
}

void TGrassShaderHAL::SetBetaMieMult(float multiplier)
{
    ms_oAtmosphere.SetAtmBetaMieMult(multiplier);
}

void TGrassShaderHAL::SetBetaRayMult(float multiplier)
{
    ms_oAtmosphere.SetAtmBetaRayMult(multiplier);
}

void TGrassShaderHAL::SetSunIntensity(float intensity)
{
    ms_oSun.SetIntensity(intensity);
}

void TGrassShaderHAL::SetSunTheta(float theta)
{
    ms_oSun.SetTheta(theta);
}

void TGrassShaderHAL::SetSun(TVector3& direction)
{
    m_oSunDirection = direction;
}

void TGrassShaderHAL::SetAmbient(TVector3& colour)
{
    m_oAmbient = colour;
}

// Light scattering needs the high-end grass path
void TGrassShaderHAL::SetLightScattering(bool lightScattering)
{
    if (!m_bHighEndGrass)
        m_bLightScattering = false;
    else
        m_bLightScattering = lightScattering;
}

// A cheap stand-in for exp(-x): 1 / (1 + x + x^2 / 2)
float TGrassShaderHAL::QuickExp(float x)
{
    return 1.0f / (x * x * 0.5f + 1.0f + x);
}

TGrassMeshHAL::TGrassMeshHAL()
{
    m_pDynamicVertexBuffer = 0;
}

TGrassMeshHAL::~TGrassMeshHAL()
{
}

bool TGrassMeshHAL::Render()
{
    if (!Validate())
    {
        return false;
    }
    if (!TMesh::Render())
    {
        return false;
    }
    GetRenderer()->GetCurrentRenderContext();
    m_pMaterial->GetRegMaterial()->AddRenderPacket(this);
    return true;
}

TObject* __stdcall TGrassMeshHAL::CreateObjectInPlace(void* p)
{
    return new (p) TGrassMeshHAL;
}

TObject* __stdcall TGrassMeshHAL::CreateObject()
{
    return new TGrassMeshHAL;
}

TObject* __stdcall TGrassMaterialHAL::CreateObjectInPlace(void* p)
{
    return new (p) TGrassMaterialHAL;
}

TObject* __stdcall TGrassMaterialHAL::CreateObject()
{
    return new TGrassMaterialHAL;
}

void TGrassShaderHAL::ValidateMeshType1()
{
    if (m_unkE4 != 0)
    {
        m_unkE4->Validate();
    }
    if (m_unkE8 != 0)
    {
        m_unkE8->Validate();
    }
}

void TGrassShaderHAL::InvalidateMeshType1()
{
    if (m_unkE4 != 0)
    {
        m_unkE4->Invalidate();
    }
    if (m_unkE8 != 0)
    {
        m_unkE8->Invalidate();
    }
}


} // namespace Toshi
