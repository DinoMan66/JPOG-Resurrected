// Water material, mesh and shader: accessors and empty overrides.
#include "TTerrainShaderD3D.h"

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

bool TWaterMeshHAL::Lock(LockBuffer*)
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

} // namespace Toshi
