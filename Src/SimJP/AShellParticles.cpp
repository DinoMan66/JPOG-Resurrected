// AShellParticles: the shell casings thrown out by a gun.
#include "AShellParticles.h"
#include "AAnimatableObject.h"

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

AShellParticles::~AShellParticles()
{
}

void AShellParticles::Render()
{
    AAnimatableObject* mesh = g_853840->GetAnimatableMesh(m_eMesh);
    if (!mesh)
    {
        return;
    }
    mesh->SetTranslateDirect(m_oMeshPosition);
    Toshi::TQuaternion rotation = Toshi::TQuaternion::IDENTITY;
    rotation.SetRotation(m_oRotationAxis, m_fRotationAngle);
    mesh->SetQuatDirect(rotation);
}

AShellParticles::AShellParticles()
{
    m_fRotationAngle = 0.0f;
    m_fEjectionForce = m_fWeight * 5.5f;
    m_eMesh = static_cast<AParticleSystem::MESH>(0x10);
}
