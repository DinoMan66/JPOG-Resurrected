// AParticleSystem: the meshes that the particles are drawn with, and the effects that wait for their use. In a file of its own: it calls the
// constructors and destructors of all effects out of line.
#include "AParticleSystem.h"
#include "AApplication.h"
#include "AParticles.h"
#include "ARootTask.h"
#include "ARopeParticles.h"
#include "AShellParticles.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TSysShader.h"

extern AApplication g_oTheApp;

// Brings the number of free meshes to the one that the detail setting asks for, and makes all effects of each kind the first time.
void AParticleSystem::CreateMeshes()
{
    Toshi::TSysShader* shader = static_cast<Toshi::TSysShader*>(
        g_oTheApp.GetRootTask()->GetRenderInterface()->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(8)));
    if (m_oFreeMeshes.Count() > m_iMaxNumMeshes)
    {
        while (m_oFreeMeshes.Count() > m_iMaxNumMeshes)
        {
            delete m_oFreeMeshes.RemoveHead();
        }
    }
    else
    {
        for (int mesh = m_oFreeMeshes.Count(); mesh < m_iMaxNumMeshes; mesh++)
        {
            AMeshNode* node = new AMeshNode;
            node->m_pMesh = shader->CreateMesh(0);
            if (node->m_pMesh != 0 && node->m_pMesh->Create(100, 1024, 1536) == true)
            {
                node->m_pMesh->SetMaterial(m_apSysMaterials[0]);
                m_oFreeMeshes.InsertHead(node);
            }
            else
            {
                if (node->m_pMesh != 0)
                {
                    node->m_pMesh->DestroyResource();
                    node->m_pMesh = 0;
                }
                delete node;
                break;
            }
        }
    }

    MATERIAL materials[NUM_PARTICLES] = {
        MATERIAL_SMOKE2, MATERIAL_FIRE, MATERIAL_FIRE, MATERIAL_FIRE,
        MATERIAL_SMOKE2, MATERIAL_TORN128, MATERIAL_BLOODPAR, MATERIAL_NONE,
        MATERIAL_NONE, MATERIAL_NONE, MATERIAL_NONE, MATERIAL_SMOKE2,
        MATERIAL_PUFCLD, MATERIAL_FWAVE128, MATERIAL_ROPE, MATERIAL_FWAVE128,
        MATERIAL_LFLARE2, MATERIAL_LFLARE2, MATERIAL_LFLARE2, MATERIAL_LFLARE2,
        MATERIAL_SMOKE2, MATERIAL_NONE, MATERIAL_BFLY01, MATERIAL_PUFCLD
    };
    if (m_pParticlesNodes != 0)
    {
        return;
    }

    int nextNode = 0;
    int numNodes = 0;
    int type;
    for (type = 0; type < NUM_PARTICLES; type++)
    {
        numNodes += m_aiNumSystems[type];
    }
    m_pParticlesNodes = new AParticlesNode[numNodes];
    for (type = 0; type < NUM_PARTICLES; type++)
    {
        if (m_aiNumSystems[type] > 0)
        {
            switch (type)
            {
            case PARTICLES_GENERIC:
                m_apParticles[type] = new ASmokeParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_SPARK:
                m_apParticles[type] = new ASparkParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_FIRE:
                m_apParticles[type] = new AFireParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_FIREDISASTER:
                m_apParticles[type] = new AFireDisasterParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_SPLASH:
                m_apParticles[type] = new ASplashParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_TORNADO:
                m_apParticles[type] = new ATornadoParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_BLOOD:
                m_apParticles[type] = new ABloodParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_DEBRIS:
                m_apParticles[type] = new ADebrisParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_BIRDS:
                m_apParticles[type] = new AFlyingModelParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_FISH:
                m_apParticles[type] = new AFishParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_SHELL:
                m_apParticles[type] = new AShellParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_MIST:
                m_apParticles[type] = new AMistParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_CLOUDS:
                m_apParticles[type] = new ACloudParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_AVOIDANCEBECON:
                m_apParticles[type] = new AAvoidanceBeconParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_MUSTERPULSE:
                m_apParticles[type] = new AMusterPulseParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_ROPE:
                m_apParticles[type] = new ARopeParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_ELECTRICFENCE:
                m_apParticles[type] = new AElectricFenceParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_LENSFLARE:
                m_apParticles[type] = new ALensFlareParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_LENSFLAREGROUP:
                m_apParticles[type] = new ALensFlareGroupParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_LENSFLARELOCATOR:
                m_apParticles[type] = new ALensFlareLocatorParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_SWARM:
                m_apParticles[type] = new ASwarmParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_RAT:
                m_apParticles[type] = new ALandModelParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_BUTTERFLY:
                m_apParticles[type] = new AButterflyParticles[m_aiNumSystems[type]];
                break;
            case PARTICLES_PUFFCLOUD:
                m_apParticles[type] = new APuffCloudParticles[m_aiNumSystems[type]];
                break;
            }
        }
        for (int i = 0; i < m_aiNumSystems[type]; i++)
        {
            AParticlesNode* node = &m_pParticlesNodes[nextNode++];
            node->m_eType = type;
            switch (type)
            {
            case PARTICLES_GENERIC:
                node->m_pParticles = &static_cast<ASmokeParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_SPARK:
                node->m_pParticles = &static_cast<ASparkParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_FIRE:
                node->m_pParticles = &static_cast<AFireParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_FIREDISASTER:
                node->m_pParticles = &static_cast<AFireDisasterParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_SPLASH:
                node->m_pParticles = &static_cast<ASplashParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_TORNADO:
                node->m_pParticles = &static_cast<ATornadoParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_BLOOD:
                node->m_pParticles = &static_cast<ABloodParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_DEBRIS:
                node->m_pParticles = &static_cast<ADebrisParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_BIRDS:
                node->m_pParticles = &static_cast<AFlyingModelParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_FISH:
                node->m_pParticles = &static_cast<AFishParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_SHELL:
                node->m_pParticles = &static_cast<AShellParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_MIST:
                node->m_pParticles = &static_cast<AMistParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_CLOUDS:
                node->m_pParticles = &static_cast<ACloudParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_AVOIDANCEBECON:
                node->m_pParticles = &static_cast<AAvoidanceBeconParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_MUSTERPULSE:
                node->m_pParticles = &static_cast<AMusterPulseParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_ROPE:
                node->m_pParticles = &static_cast<ARopeParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_ELECTRICFENCE:
                node->m_pParticles = &static_cast<AElectricFenceParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_LENSFLARE:
                node->m_pParticles = &static_cast<ALensFlareParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_LENSFLAREGROUP:
                node->m_pParticles = &static_cast<ALensFlareGroupParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_LENSFLARELOCATOR:
                node->m_pParticles = &static_cast<ALensFlareLocatorParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_SWARM:
                node->m_pParticles = &static_cast<ASwarmParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_RAT:
                node->m_pParticles = &static_cast<ALandModelParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_BUTTERFLY:
                node->m_pParticles = &static_cast<AButterflyParticles*>(m_apParticles[type])[i];
                break;
            case PARTICLES_PUFFCLOUD:
                node->m_pParticles = &static_cast<APuffCloudParticles*>(m_apParticles[type])[i];
                break;
            }
            node->m_pParticles->SetMaterial(materials[type]);
            m_aoFreeParticles[type].InsertHead(node);
        }
    }
}

// Stops every effect, and gives the effects back
void AParticleSystem::DestroyMeshes()
{
    Toshi::TNodeList<AParticlesNode>::Iterator it = m_oActiveParticles.Begin();
    while (it != Toshi::TNodeList<AParticlesNode>::Iterator(m_oActiveParticles.End()))
    {
        AParticlesNode* node = it.Get();
        ++it;
        m_oActiveParticles.Remove(node);
        node->m_pParticles->Deinitialize();
        m_aoFreeParticles[node->m_eType].InsertHead(node);
    }
    it = m_oPreSceneParticles.Begin();
    while (it != Toshi::TNodeList<AParticlesNode>::Iterator(m_oPreSceneParticles.End()))
    {
        AParticlesNode* node = it.Get();
        ++it;
        m_oPreSceneParticles.Remove(node);
        node->m_pParticles->Deinitialize();
        m_aoFreeParticles[node->m_eType].InsertHead(node);
    }

    if (m_pParticlesNodes != 0)
    {
        for (int type = 0; type < NUM_PARTICLES; type++)
        {
            m_aoFreeParticles[type].RemoveAll();
            switch (type)
            {
            case PARTICLES_GENERIC:
                delete[] static_cast<ASmokeParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_SPARK:
                delete[] static_cast<ASparkParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_FIRE:
                delete[] static_cast<AFireParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_FIREDISASTER:
                delete[] static_cast<AFireDisasterParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_SPLASH:
                delete[] static_cast<ASplashParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_TORNADO:
                delete[] static_cast<ATornadoParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_BLOOD:
                delete[] static_cast<ABloodParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_DEBRIS:
                delete[] static_cast<ADebrisParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_BIRDS:
                delete[] static_cast<AFlyingModelParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_FISH:
                delete[] static_cast<AFishParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_SHELL:
                delete[] static_cast<AShellParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_MIST:
                delete[] static_cast<AMistParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_CLOUDS:
                delete[] static_cast<ACloudParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_AVOIDANCEBECON:
                delete[] static_cast<AAvoidanceBeconParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_MUSTERPULSE:
                delete[] static_cast<AMusterPulseParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_ROPE:
                delete[] static_cast<ARopeParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_ELECTRICFENCE:
                delete[] static_cast<AElectricFenceParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_LENSFLARE:
                delete[] static_cast<ALensFlareParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_LENSFLAREGROUP:
                delete[] static_cast<ALensFlareGroupParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_LENSFLARELOCATOR:
                delete[] static_cast<ALensFlareLocatorParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_SWARM:
                delete[] static_cast<ASwarmParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_RAT:
                delete[] static_cast<ALandModelParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_BUTTERFLY:
                delete[] static_cast<AButterflyParticles*>(m_apParticles[type]);
                break;
            case PARTICLES_PUFFCLOUD:
                delete[] static_cast<APuffCloudParticles*>(m_apParticles[type]);
                break;
            }
            m_apParticles[type] = 0;
        }
        delete[] m_pParticlesNodes;
        m_pParticlesNodes = 0;
    }
}
