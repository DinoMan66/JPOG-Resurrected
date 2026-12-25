// AParticleSystem: stopping effects.
#include "AParticleSystem.h"
#include "AParticles.h"

void AParticleSystem::StopOwnedParticles(AUnit* unit)
{
    if (unit == 0)
    {
        return;
    }
    Toshi::TNodeList<AParticlesNode>::Iterator it = m_oPreSceneParticles.Begin();
    while (it != Toshi::TNodeList<AParticlesNode>::Iterator(m_oPreSceneParticles.End()))
    {
        AParticlesNode* node = it.Get();
        ++it;
        if (node->m_pParticles->GetOwner() == unit)
        {
            m_oPreSceneParticles.Remove(node);
            node->m_pParticles->Deinitialize();
            m_aoFreeParticles[node->m_eType].InsertHead(node);
        }
    }
    it = m_oActiveParticles.Begin();
    while (it != Toshi::TNodeList<AParticlesNode>::Iterator(m_oActiveParticles.End()))
    {
        AParticlesNode* node = it.Get();
        ++it;
        if (node->m_pParticles->GetOwner() == unit)
        {
            m_oActiveParticles.Remove(node);
            node->m_pParticles->Deinitialize();
            m_aoFreeParticles[node->m_eType].InsertHead(node);
        }
    }
}

void AParticleSystem::StopAllParticles()
{
    while (!m_oPreSceneParticles.IsEmpty())
    {
        AParticlesNode* node = m_oPreSceneParticles.RemoveHead();
        node->m_pParticles->Deinitialize();
        m_aoFreeParticles[node->m_eType].InsertHead(node);
    }
    while (!m_oActiveParticles.IsEmpty())
    {
        AParticlesNode* node = m_oActiveParticles.RemoveHead();
        node->m_pParticles->Deinitialize();
        m_aoFreeParticles[node->m_eType].InsertHead(node);
    }
}

void AParticleSystem::StopParticles(AParticles* particles)
{
    if (particles == 0)
    {
        return;
    }
    if (particles->vf14())
    {
        Toshi::TNodeList<AParticlesNode>::Iterator it = m_oPreSceneParticles.Begin();
        while (it != Toshi::TNodeList<AParticlesNode>::Iterator(m_oPreSceneParticles.End()))
        {
            AParticlesNode* node = it.Get();
            ++it;
            if (node->m_pParticles == particles)
            {
                m_oPreSceneParticles.Remove(node);
                node->m_pParticles->Deinitialize();
                m_aoFreeParticles[node->m_eType].InsertHead(node);
                return;
            }
        }
    }
    else
    {
        Toshi::TNodeList<AParticlesNode>::Iterator it = m_oActiveParticles.Begin();
        while (it != Toshi::TNodeList<AParticlesNode>::Iterator(m_oActiveParticles.End()))
        {
            AParticlesNode* node = it.Get();
            ++it;
            if (node->m_pParticles == particles)
            {
                m_oActiveParticles.Remove(node);
                node->m_pParticles->Deinitialize();
                m_aoFreeParticles[node->m_eType].InsertHead(node);
                return;
            }
        }
    }
}
