// AParticleSystem: its construction, and the drawing and settings of the effects.
#include "AParticleSystem.h"
#include "AAnimParticleLibrary.h"
#include "AParticles.h"
#include "TNewDelete.h"

AParticleSystem::AParticleSystem()
    : m_pParticlesNodes(0)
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
        m_apSysMaterials[i] = 0;
    }
    for (int j = 0; j < NUM_PARTICLES; j++)
    {
        m_apParticles[j] = 0;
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
            m_aoBatches[i].Render();
        }
    }
    for (int j = 0; j < NUM_MATERIAL_TEXTURES; j++)
    {
        if (m_aoBatches[j].IsUsed() == true)
        {
            m_aoBatches[j].Render();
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

// Sets how many particle systems and meshes the game keeps, by the detail option; the meshes are rebuilt if the system runs.
void __stdcall AParticleSystem::SetDetail(PARTICLEDETAIL detail)
{
    if (detail == m_eDetail)
    {
        return;
    }
    m_eDetail = detail;
    if (sm_pParticleSystem && sm_pParticleSystem->IsCreated() == true)
    {
        sm_pParticleSystem->DestroyMeshes();
    }
    m_iMaxNumMeshes = 20;
    if (detail == 0)
    {
        m_fFarDistModifier = 1.0f;
        m_iMaxVerts = 600;
        m_aiNumSystems[0] = 5;
        m_aiNumSystems[1] = 5;
        m_aiNumSystems[2] = 5;
        m_aiNumSystems[3] = 0;
        m_aiNumSystems[4] = 50;
        m_aiNumSystems[5] = 1;
        m_aiNumSystems[6] = 10;
        m_aiNumSystems[7] = 4;
        m_aiNumSystems[8] = 3;
        m_aiNumSystems[9] = 0;
        m_aiNumSystems[10] = 10;
        m_aiNumSystems[11] = 0;
        m_aiNumSystems[12] = 1;
        m_aiNumSystems[13] = 25;
        m_aiNumSystems[15] = 10;
        m_aiNumSystems[14] = 1;
        m_aiNumSystems[16] = 40;
        m_aiNumSystems[17] = 15;
        m_aiNumSystems[18] = 1;
        m_aiNumSystems[19] = 5;
        m_aiNumSystems[20] = 6;
        m_aiNumSystems[21] = 0;
        m_aiNumSystems[22] = 15;
        m_aiNumSystems[23] = 1;
        m_aiNumMeshes[0] = 8;
        m_aiNumMeshes[1] = 0;
        m_aiNumMeshes[2] = 12;
        m_aiNumMeshes[3] = 12;
        m_aiNumMeshes[4] = 12;
        m_aiNumMeshes[5] = 12;
        m_aiNumMeshes[6] = 12;
        m_aiNumMeshes[7] = 12;
        m_aiNumMeshes[8] = 12;
        m_aiNumMeshes[9] = 12;
        m_aiNumMeshes[10] = 12;
        m_aiNumMeshes[11] = 0;
        m_aiNumMeshes[12] = 0;
        m_aiNumMeshes[13] = 0;
        m_aiNumMeshes[14] = 0;
        m_aiNumMeshes[15] = 0;
        m_aiNumMeshes[16] = 12;
    }
    else if (detail == 1)
    {
        m_fFarDistModifier = 0.85f;
        m_iMaxVerts = 1300;
        m_aiNumSystems[0] = 5;
        m_aiNumSystems[1] = 5;
        m_aiNumSystems[2] = 5;
        m_aiNumSystems[3] = 0;
        m_aiNumSystems[4] = 50;
        m_aiNumSystems[5] = 1;
        m_aiNumSystems[6] = 10;
        m_aiNumSystems[7] = 4;
        m_aiNumSystems[8] = 3;
        m_aiNumSystems[9] = 0;
        m_aiNumSystems[10] = 10;
        m_aiNumSystems[11] = 0;
        m_aiNumSystems[12] = 1;
        m_aiNumSystems[13] = 25;
        m_aiNumSystems[14] = 1;
        m_aiNumSystems[15] = 10;
        m_aiNumSystems[16] = 40;
        m_aiNumSystems[17] = 15;
        m_aiNumSystems[18] = 1;
        m_aiNumSystems[19] = 5;
        m_aiNumSystems[20] = 6;
        m_aiNumSystems[21] = 0;
        m_aiNumSystems[22] = 15;
        m_aiNumSystems[23] = 1;
        m_aiNumMeshes[0] = 15;
        m_aiNumMeshes[1] = 0;
        m_aiNumMeshes[2] = 20;
        m_aiNumMeshes[3] = 20;
        m_aiNumMeshes[4] = 20;
        m_aiNumMeshes[5] = 20;
        m_aiNumMeshes[6] = 20;
        m_aiNumMeshes[7] = 20;
        m_aiNumMeshes[8] = 20;
        m_aiNumMeshes[9] = 20;
        m_aiNumMeshes[10] = 20;
        m_aiNumMeshes[11] = 0;
        m_aiNumMeshes[12] = 0;
        m_aiNumMeshes[13] = 0;
        m_aiNumMeshes[14] = 0;
        m_aiNumMeshes[15] = 0;
        m_aiNumMeshes[16] = 20;
    }
    else
    {
        m_fFarDistModifier = 0.7f;
        m_iMaxVerts = 2000;
        m_aiNumSystems[0] = 5;
        m_aiNumSystems[1] = 5;
        m_aiNumSystems[2] = 5;
        m_aiNumSystems[3] = 0;
        m_aiNumSystems[4] = 50;
        m_aiNumSystems[5] = 1;
        m_aiNumSystems[6] = 10;
        m_aiNumSystems[7] = 4;
        m_aiNumSystems[8] = 3;
        m_aiNumSystems[9] = 0;
        m_aiNumSystems[10] = 10;
        m_aiNumSystems[11] = 0;
        m_aiNumSystems[12] = 1;
        m_aiNumSystems[13] = 25;
        m_aiNumSystems[14] = 1;
        m_aiNumSystems[15] = 10;
        m_aiNumSystems[16] = 40;
        m_aiNumSystems[17] = 15;
        m_aiNumSystems[18] = 1;
        m_aiNumSystems[19] = 5;
        m_aiNumSystems[20] = 6;
        m_aiNumSystems[21] = 0;
        m_aiNumSystems[22] = 15;
        m_aiNumSystems[23] = 1;
        m_aiNumMeshes[0] = 20;
        m_aiNumMeshes[1] = 0;
        m_aiNumMeshes[2] = 30;
        m_aiNumMeshes[3] = 30;
        m_aiNumMeshes[4] = 30;
        m_aiNumMeshes[5] = 30;
        m_aiNumMeshes[6] = 30;
        m_aiNumMeshes[7] = 30;
        m_aiNumMeshes[8] = 30;
        m_aiNumMeshes[9] = 30;
        m_aiNumMeshes[10] = 30;
        m_aiNumMeshes[11] = 0;
        m_aiNumMeshes[12] = 0;
        m_aiNumMeshes[13] = 0;
        m_aiNumMeshes[14] = 0;
        m_aiNumMeshes[15] = 0;
        m_aiNumMeshes[16] = 30;
    }
    if (sm_pParticleSystem && sm_pParticleSystem->IsCreated() == true)
    {
        sm_pParticleSystem->CreateMeshes();
        sm_pParticleSystem->CreateModels();
    }
}


void AParticleSystem::OnDestroy()
{
    DestroyMeshes();
    delete m_pAnimParticleLibrary;
    m_pAnimParticleLibrary = 0;
}
