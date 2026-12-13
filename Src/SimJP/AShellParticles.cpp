// AShellParticles: the shell casings thrown out by a gun.
#include "AShellParticles.h"

AParticleSystem::MESH AShellParticles::GetMeshType()
{
    return m_eMesh;
}

void AShellParticles::SetEjectionForce(const float& force)
{
    m_fEjectionForce = force;
}

void AShellParticles::SetModel(AParticleSystem::MESH mesh)
{
    m_eMesh = mesh;
}

void AShellParticles::SetForceDir(const Toshi::TVector3& direction)
{
    m_vecForceDir = direction;
}
