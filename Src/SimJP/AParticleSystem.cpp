// AParticleSystem: owns the particle effects and their meshes.
#include "AParticleSystem.h"
#include "TNewDelete.h"
#include "TCString.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AParticleSystem)

const Toshi::TCString& AParticleSystem::GetMeshName(MESH mesh)
{
    return g_8ae080[mesh];
}

unsigned int AParticleSystem::GetNumClipPlanes()
{
    return m_uiNumClipPlanes;
}

Toshi::TPlane* AParticleSystem::GetCurClipPlanes()
{
    return reinterpret_cast<Toshi::TPlane*>(m_aClipPlaneData);
}

const Toshi::TVector3& AParticleSystem::GetUpVertOffset()
{
    return m_oUpVertOffset;
}

const Toshi::TVector3& AParticleSystem::GetRightVertOffset()
{
    return m_oRightVertOffset;
}

const Toshi::TVector3& AParticleSystem::GetBRVertOffset()
{
    return m_oBRVertOffset;
}

const Toshi::TVector3& AParticleSystem::GetBLVertOffset()
{
    return m_oBLVertOffset;
}

const Toshi::TVector3& AParticleSystem::GetTRVertOffset()
{
    return m_oTRVertOffset;
}

const Toshi::TVector3& AParticleSystem::GetTLVertOffset()
{
    return m_oTLVertOffset;
}

AAnimParticleLibrary* AParticleSystem::GetAnimParticleLibrary()
{
    return m_pAnimParticleLibrary;
}

void AParticleSystem::InitParticleTweak()
{
}

ARainParticles* AParticleSystem::CreateRainParticles()
{
    return 0;
}

bool AParticleSystem::OnResetDevice()
{
    CreateMeshes();
    return true;
}

bool AParticleSystem::OnLostDevice()
{
    DestroyMeshes();
    return true;
}

ASparkParticles* AParticleSystem::CreateConstantSparkParticles(const Toshi::TVector3& position, const Toshi::TVector3& direction, float a, float b, float c, float d, float e, float f)
{
    return 0;
}
