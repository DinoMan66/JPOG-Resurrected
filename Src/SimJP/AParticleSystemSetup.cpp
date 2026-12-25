// AParticleSystem: its construction, and the drawing and settings of the effects.
#include "AParticleSystem.h"
#include "AAnimParticleLibrary.h"
#include "AParticles.h"
#include "TNewDelete.h"

AParticleSystem::AParticleSystem()
    : m_unk3CC(0)
{
    m_pAnimParticleLibrary = 0;
    sm_pParticleSystem = this;
    m_aoClipPlanes[0].Set(Toshi::TVector3::VEC_POSX, 1.0f);
    m_aoClipPlanes[1].Set(Toshi::TVector3::VEC_NEGX, 1.0f);
    m_aoClipPlanes[2].Set(Toshi::TVector3::VEC_POSY, 1.0f);
    m_aoClipPlanes[3].Set(Toshi::TVector3::VEC_NEGY, 1.0f);
    m_aoClipPlanes[4].Set(Toshi::TVector3::VEC_POSZ, 1.0f);
    m_aoClipPlanes[5].Set(Toshi::TVector3::VEC_NEGZ, 1.0f);
    for (int i = 0; i < NUM_MATERIAL_TEXTURES; i++)
    {
        m_apMaterials[i] = 0;
        m_aiUnk58[i] = 0;
    }
    for (int j = 0; j < NUM_PARTICLES; j++)
    {
        m_aiUnk36C[j] = 0;
        m_aiNumSystems[j] = 1;
    }
    g_853840 = this;
}

void AParticleSystem::PreSceneRender(Toshi::TPlane* planes, unsigned int count)
{
    for (int i = 0; i < NUM_MATERIAL_TEXTURES; i++)
    {
        for (Toshi::TNodeList<AParticlesNode>::Iterator it = m_oPreSceneParticles.Begin(); it != Toshi::TNodeList<AParticlesNode>::Iterator(m_oPreSceneParticles.End()); ++it)
        {
            if (it->m_pParticles->GetMaterial() == i)
            {
                it->m_pParticles->Render();
            }
        }
        if (m_aoBatches[i].IsUsed() == true)
        {
            m_aoBatches[i].f6d47d0();
        }
    }
    for (int j = 0; j < NUM_MATERIAL_TEXTURES; j++)
    {
        if (m_aoBatches[j].IsUsed() == true)
        {
            m_aoBatches[j].f6d47d0();
        }
    }
}

void AParticleSystem::LoadParticleSettingsLibrary()
{
    if (m_pAnimParticleLibrary)
    {
        delete m_pAnimParticleLibrary;
    }
    m_pAnimParticleLibrary = new AAnimParticleLibrary();
    m_pAnimParticleLibrary->Create("Data/Particle/DinoPar.ini");
}

void AParticleSystem::OnDestroy()
{
    DestroyMeshes();
    delete m_pAnimParticleLibrary;
    m_pAnimParticleLibrary = 0;
}
