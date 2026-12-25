// AParticleSystem: owns the particle effects and their meshes.
#include "AParticleSystem.h"
#include "AParticles.h"
#include "TNewDelete.h"
#include "TCString.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AParticleSystem)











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

bool AParticleSystem::OnUpdate(float deltaTime)
{
    if (m_oActiveParticles.Count() > 0)
    {
        for (Toshi::TNodeList<AParticlesNode>::Iterator it = m_oActiveParticles.Begin(); it != Toshi::TNodeList<AParticlesNode>::Iterator(m_oActiveParticles.End());)
        {
            Toshi::TNodeList<AParticlesNode>::Iterator next = it;
            ++next;
            AParticlesNode* node = it.Get();
            if (!node->m_pParticles->Update(deltaTime))
            {
                m_oActiveParticles.Remove(node);
                node->m_pParticles->Deinitialize();
                m_aoFreeParticles[node->m_eType].InsertHead(node);
            }
            it = next;
        }
        for (Toshi::TNodeList<AParticlesNode>::Iterator preScene = m_oPreSceneParticles.Begin(); preScene != Toshi::TNodeList<AParticlesNode>::Iterator(m_oPreSceneParticles.End());)
        {
            Toshi::TNodeList<AParticlesNode>::Iterator next = preScene;
            ++next;
            AParticlesNode* node = preScene.Get();
            if (!node->m_pParticles->Update(deltaTime))
            {
                // the original takes it from the other list, so the counts are wrong afterwards
                m_oActiveParticles.Remove(node);
                node->m_pParticles->Deinitialize();
                m_aoFreeParticles[node->m_eType].InsertHead(node);
            }
            preScene = next;
        }
    }
    return true;
}
