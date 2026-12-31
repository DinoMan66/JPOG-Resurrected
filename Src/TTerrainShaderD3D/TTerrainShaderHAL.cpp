// Terrain material, mesh and shader: accessors and empty overrides.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TNewDelete.h"
#include "TRegMaterial.h"

namespace Toshi {

void TTerrainMaterialHAL::SetUVMatrix(TMatrix44*, int)
{
}

TTerrainShaderHAL* TTerrainMaterialHAL::GetShader()
{
    return static_cast<TTerrainShaderHAL*>(m_pShader);
}

TRenderD3DInterface* TTerrainMaterialHAL::GetRenderer() const
{
    return static_cast<TRenderD3DInterface*>(m_pRenderer);
}

bool TTerrainMeshHAL::RenderDecal(TTerrainDecal*)
{
    return true;
}

TTerrainMaterialHAL* TTerrainMeshHAL::GetMaterial()
{
    return static_cast<TTerrainMaterialHAL*>(m_pMaterial);
}

void TTerrainShaderHAL::SetOffsets_NearestNeighbors()
{
    SetOffsets(4);
}

void TTerrainShaderHAL::SetOffsets_Blur()
{
    SetOffsets(3);
}

void TTerrainShaderHAL::SetOffsets_Step2()
{
    SetOffsets(2);
}

void TTerrainShaderHAL::SetOffsets_Step1()
{
    SetOffsets(1);
}

void TTerrainShaderHAL::SetOffsets_ZeroOffsets()
{
    SetOffsets(0);
}

bool TTerrainShaderHAL::IsHighEndWater()
{
    return m_bHighEndWater;
}

bool TTerrainShaderHAL::IsTerrainDetailPass()
{
    return m_bTerrainDetailPass;
}

bool TTerrainShaderHAL::IsHighEndTerrain()
{
    return m_bHighEndTerrain;
}

TAtmosphere* TTerrainShaderHAL::GetAtmosphere()
{
    return &ms_oAtmosphere;
}

TSun* TTerrainShaderHAL::GetSun()
{
    return &ms_oSun;
}

float TTerrainShaderHAL::GetScatteringFar()
{
    return ms_fScatteringFar;
}

float TTerrainShaderHAL::GetScatteringNear()
{
    return ms_fScatteringNear;
}

float TTerrainShaderHAL::GetReflectance()
{
    return ms_fReflectance;
}

float TTerrainShaderHAL::GetHG()
{
    return ms_fHG;
}

float TTerrainShaderHAL::GetInscatteringMult()
{
    return ms_fInscatteringMult;
}

float TTerrainShaderHAL::GetBetaMieMult()
{
    return ms_fBetaMieMult;
}

float TTerrainShaderHAL::GetBetaRayMult()
{
    return ms_fBetaRayMult;
}

float TTerrainShaderHAL::GetSunIntensity()
{
    return ms_fSunIntensity;
}

float TTerrainShaderHAL::GetSunTheta()
{
    return ms_fSunTheta;
}

float TTerrainShaderHAL::GetDropletMaxSize()
{
    return m_fDropletMaxSize;
}

float TTerrainShaderHAL::GetDropletMinSize()
{
    return m_fDropletMinSize;
}

float TTerrainShaderHAL::GetWindY()
{
    return m_fWindY;
}

float TTerrainShaderHAL::GetWindX()
{
    return m_fWindX;
}

float TTerrainShaderHAL::GetDropletFreq()
{
    return m_fDropletFreq;
}

void TTerrainShaderHAL::SetScatteringFar(float scattering)
{
    ms_fScatteringFar = scattering;
}

void TTerrainShaderHAL::SetScatteringNear(float scattering)
{
    ms_fScatteringNear = scattering;
}

void TTerrainShaderHAL::SetReflectance(float reflectance)
{
    ms_fReflectance = reflectance;
}

void TTerrainShaderHAL::SetWindY(float wind)
{
    m_fWindY = wind;
}

void TTerrainShaderHAL::SetWindX(float wind)
{
    m_fWindX = wind;
}

void TTerrainShaderHAL::SetDropletFreq(float frequency)
{
    m_fDropletFreq = frequency;
}

unsigned long TTerrainShaderHAL::GetPixelShaderHandle()
{
    Validate();
    return m_dwPixelShader;
}

unsigned long TTerrainShaderHAL::GetVertexShaderHandle()
{
    Validate();
    return m_dwVertexShader;
}

void TTerrainShaderHAL::SetWaterHeight(float)
{
}

void TTerrainShaderHAL::SetGrassModulateScale(float scale)
{
    m_fGrassModulateScale = scale;
}

void TTerrainShaderHAL::OnDestroy()
{
    TResource::OnDestroy();
}

bool TTerrainShaderHAL::IsVolumeTextureMipping() const
{
    return m_bVolumeTextureMipping;
}

TTerrainMaterial* TTerrainShaderHAL::CreateDecalMaterial(const char*)
{
    return 0;
}

TOrderTable* TTerrainShaderHAL::GetOrderTable()
{
    return &m_oOrderTable;
}

void __stdcall TTerrainMaterialHAL::DeinitialiseStatic()
{
}

void __stdcall TTerrainMaterialHAL::InitialiseStatic()
{
}

TClass& TTerrainMaterialHAL::GetClass() const
{
    return m_sClass;
}

void __stdcall TTerrainMeshHAL::DeinitialiseStatic()
{
}

void __stdcall TTerrainMeshHAL::InitialiseStatic()
{
}

TClass& TTerrainMeshHAL::GetClass() const
{
    return m_sClass;
}

void __stdcall TTerrainShaderHAL::DeinitialiseStatic()
{
}

void __stdcall TTerrainShaderHAL::InitialiseStatic()
{
}

TClass& TTerrainShaderHAL::GetClass() const
{
    return m_sClass;
}

void TTerrainShaderHAL::SetHG(float g)
{
    ms_oAtmosphere.SetAtmHGg(g);
}

void TTerrainShaderHAL::SetInscatteringMult(float multiplier)
{
    ms_oAtmosphere.SetAtmInscatteringMult(multiplier);
}

void TTerrainShaderHAL::SetBetaMieMult(float multiplier)
{
    ms_oAtmosphere.SetAtmBetaMieMult(multiplier);
}

void TTerrainShaderHAL::SetBetaRayMult(float multiplier)
{
    ms_oAtmosphere.SetAtmBetaRayMult(multiplier);
}

void TTerrainShaderHAL::SetSunIntensity(float intensity)
{
    ms_oSun.SetIntensity(intensity);
}

void TTerrainShaderHAL::SetSunTheta(float theta)
{
    ms_oSun.SetTheta(theta);
}

void TTerrainShaderHAL::SetDropletMinMaxSize(float minSize, float maxSize)
{
    m_fDropletMinSize = minSize;
    m_fDropletMaxSize = maxSize;
}

void TTerrainShaderHAL::SetSkyBlend(int from, int to, float blend)
{
    m_iSkyBlendFrom = from;
    m_iSkyBlendTo = to;
    m_fSkyBlend = blend;
}

void TTerrainShaderHAL::SetSkyTex(int index, IDirect3DTexture8* texture)
{
    m_apSkyTextures[index] = texture;
}

void TTerrainShaderHAL::SetLightColours(TVector3& first, TVector3& second)
{
    m_oLightColour = first;
    m_oSecondLightColour = second;
}

TTerrainMaterialHAL::TTerrainMaterialHAL()
{
}

TTerrainMaterialHAL::~TTerrainMaterialHAL()
{
    TRegMaterial* regMaterial = GetRegMaterial();
    if (regMaterial)
        regMaterial->GetOrderTable()->DeregisterMaterial(regMaterial);
}

TTerrainMeshHAL::TTerrainMeshHAL()
{
}

TTerrainMeshHAL::~TTerrainMeshHAL()
{
}

TObject* __stdcall TTerrainMeshHAL::CreateObjectInPlace(void* p)
{
    return new (p) TTerrainMeshHAL;
}

TObject* __stdcall TTerrainMeshHAL::CreateObject()
{
    return new TTerrainMeshHAL;
}

TObject* __stdcall TTerrainMaterialHAL::CreateObjectInPlace(void* p)
{
    return new (p) TTerrainMaterialHAL;
}

TObject* __stdcall TTerrainMaterialHAL::CreateObject()
{
    return new TTerrainMaterialHAL;
}

void TTerrainShaderHAL::DestroyTextureRenderTargets()
{
    for (int i = 0; i < 5; i++) {
        if (m_apEnvMapSurfaces[i] != 0) {
            SAFE_RELEASE(m_apEnvMapSurfaces[i]);
            m_apEnvMapSurfaces[i] = 0;
        }
        if (m_apEnvMapTextures[i] != 0) {
            SAFE_RELEASE(m_apEnvMapTextures[i]);
            m_apEnvMapTextures[i] = 0;
        }
    }
    if (m_unk334 != 0) {
        SAFE_RELEASE_CLEAR(m_unk334);
    }
}

} // namespace Toshi
