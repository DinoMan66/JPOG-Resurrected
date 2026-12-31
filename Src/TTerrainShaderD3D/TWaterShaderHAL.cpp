// Water material, mesh and shader: accessors and empty overrides.
#define TTERRAINSHADERD3D_EXPORTS
#include "TTerrainShaderD3D.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"

namespace Toshi {

TWaterMaterialHAL::~TWaterMaterialHAL()
{
}

void TWaterMaterialHAL::PostRender()
{
}

void TWaterMaterialHAL::PreRender()
{
}

TWaterShaderHAL* TWaterMaterialHAL::GetShader()
{
    return static_cast<TWaterShaderHAL*>(m_pShader);
}

bool TWaterMeshHAL::ComputeHeightStream()
{
    return true;
}

bool TWaterMeshHAL::Render()
{
    return true;
}

void TWaterMeshHAL::Unlock(unsigned int, unsigned int)
{
}

bool TWaterMeshHAL::Lock(TLockBuffer*)
{
    return false;
}

void TWaterMeshHAL::Deallocate()
{
}

bool TWaterMeshHAL::Allocate()
{
    return true;
}

TVector4& TWaterMeshHAL::GetAverageWorldspaceCentre()
{
    return m_oAverageWorldspaceCentre;
}

TWaterMaterialHAL* TWaterMeshHAL::GetMaterial()
{
    return static_cast<TWaterMaterialHAL*>(m_pMaterial);
}

TWaterShaderHAL* TWaterMeshHAL::GetShader()
{
    return static_cast<TWaterShaderHAL*>(m_pShader);
}

void TWaterShaderHAL::OnDestroy()
{
    if (m_unk34 != 0)
    {
        m_unk34->DestroyResource();
        m_unk34 = 0;
    }
    m_pTerrain = 0;
    TResource::OnDestroy();
}

// The water shader makes no materials of its own
TWaterMaterial* TWaterShaderHAL::CreateMaterial(const char*)
{
    return 0;
}

TWaterMesh* TWaterShaderHAL::CreateMesh(const char* name)
{
    TWaterMeshHAL* mesh = (TWaterMeshHAL*)m_pRenderer->CreateResource(&TWaterMeshHAL::m_sClass, name, this);
    mesh->SetShader(this);
    return mesh;
}

TWaterShaderHAL::~TWaterShaderHAL()
{
}

void TWaterShaderHAL::SetSun(TVector3&)
{
}

void TWaterShaderHAL::SetAmbient(TVector3&)
{
}

float TWaterShaderHAL::GetReflectance()
{
    return ms_fReflectance;
}

float TWaterShaderHAL::GetHG()
{
    return ms_fHG;
}

float TWaterShaderHAL::GetInscatteringMult()
{
    return ms_fInscatteringMult;
}

float TWaterShaderHAL::GetBetaMieMult()
{
    return ms_fBetaMieMult;
}

float TWaterShaderHAL::GetBetaRayMult()
{
    return ms_fBetaRayMult;
}

float TWaterShaderHAL::GetSunIntensity()
{
    return ms_fSunIntensity;
}

float TWaterShaderHAL::GetSunTheta()
{
    return ms_fSunTheta;
}

void TWaterShaderHAL::SetReflectance(float reflectance)
{
    ms_fReflectance = reflectance;
}

void TWaterShaderHAL::Render(TRenderPacket*)
{
}

bool TWaterShaderHAL::Render()
{
    return true;
}

void TWaterShaderHAL::SetLightColours(TVector3&, TVector3&)
{
}

TRenderD3DInterface* TWaterShaderHAL::GetRenderer() const
{
    return (TRenderD3DInterface*)m_pRenderer;
}

void __stdcall TWaterMaterialHAL::DeinitialiseStatic()
{
}

void __stdcall TWaterMaterialHAL::InitialiseStatic()
{
}

TClass& TWaterMaterialHAL::GetClass() const
{
    return m_sClass;
}

void __stdcall TWaterMeshHAL::DeinitialiseStatic()
{
}

void __stdcall TWaterMeshHAL::InitialiseStatic()
{
}

TClass& TWaterMeshHAL::GetClass() const
{
    return m_sClass;
}

void __stdcall TWaterShaderHAL::DeinitialiseStatic()
{
}

void __stdcall TWaterShaderHAL::InitialiseStatic()
{
}

TClass& TWaterShaderHAL::GetClass() const
{
    return m_sClass;
}

TAtmosphere TWaterShaderHAL::ms_oAtmosphere;
TSun TWaterShaderHAL::ms_oSun;

void TWaterShaderHAL::SetHG(float g)
{
    ms_oAtmosphere.SetAtmHGg(g);
}

void TWaterShaderHAL::SetInscatteringMult(float multiplier)
{
    ms_oAtmosphere.SetAtmInscatteringMult(multiplier);
}

void TWaterShaderHAL::SetBetaMieMult(float multiplier)
{
    ms_oAtmosphere.SetAtmBetaMieMult(multiplier);
}

void TWaterShaderHAL::SetBetaRayMult(float multiplier)
{
    ms_oAtmosphere.SetAtmBetaRayMult(multiplier);
}

void TWaterShaderHAL::SetSunIntensity(float intensity)
{
    ms_oSun.SetIntensity(intensity);
}

void TWaterShaderHAL::SetSunTheta(float theta)
{
    ms_oSun.SetTheta(theta);
}

TWaterMaterialHAL::TWaterMaterialHAL()
{
}

TWaterMeshHAL::~TWaterMeshHAL()
{
}

TWaterShaderHAL::TWaterShaderHAL()
{
}

TWaterMeshHAL::TWaterMeshHAL()
{
}

TObject* __stdcall TWaterMeshHAL::CreateObjectInPlace(void* p)
{
    return new (p) TWaterMeshHAL;
}

TObject* __stdcall TWaterMeshHAL::CreateObject()
{
    return new TWaterMeshHAL;
}

TObject* __stdcall TWaterMaterialHAL::CreateObjectInPlace(void* p)
{
    return new (p) TWaterMaterialHAL;
}

TObject* __stdcall TWaterMaterialHAL::CreateObject()
{
    return new TWaterMaterialHAL;
}

TObject* __stdcall TWaterShaderHAL::CreateObjectInPlace(void* p)
{
    return new (p) TWaterShaderHAL;
}

TObject* __stdcall TWaterShaderHAL::CreateObject()
{
    return new TWaterShaderHAL;
}

} // namespace Toshi
