// AParticleSystem: handing out the effects that are kept ready.
#include "AParticleSystem.h"
#include "AParticles.h"
#include "ARopeParticles.h"
#include "AShellParticles.h"

AAvoidanceBeconParticles* AParticleSystem::CreateWaterSplashParticles(const Toshi::TVector3& position)
{
    if (m_aoFreeParticles[PARTICLES_AVOIDANCEBECON].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_AVOIDANCEBECON].RemoveHead();
        node->m_pParticles->SetNumParticles(1);
        node->m_pParticles->SetMaterial(MATERIAL_FWAVE128);
        node->m_pParticles->SetPosition(position);
        static_cast<AAvoidanceBeconParticles*>(node->m_pParticles)->vf20(true);
        node->m_pParticles->Initialize();
        m_oActiveParticles.InsertTail(node);
        return static_cast<AAvoidanceBeconParticles*>(node->m_pParticles);
    }
    return 0;
}

AShellParticles* AParticleSystem::CreateShell(const Toshi::TVector3& position, const Toshi::TVector3& forceDir, MESH mesh)
{
    if (m_aoFreeParticles[PARTICLES_SHELL].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_SHELL].RemoveHead();
        node->m_pParticles->SetNumParticles(1);
        node->m_pParticles->SetPosition(position);
        static_cast<AShellParticles*>(node->m_pParticles)->SetForceDir(forceDir);
        node->m_pParticles->Initialize();
        m_oActiveParticles.InsertTail(node);
        return static_cast<AShellParticles*>(node->m_pParticles);
    }
    return 0;
}

AAvoidanceBeconParticles* AParticleSystem::CreateAvoidanceBeconParticles(const Toshi::TVector3& position)
{
    if (m_aoFreeParticles[PARTICLES_AVOIDANCEBECON].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_AVOIDANCEBECON].RemoveHead();
        node->m_pParticles->SetNumParticles(2);
        node->m_pParticles->SetMaterial(MATERIAL_FWAVE128);
        node->m_pParticles->SetPosition(position);
        node->m_pParticles->Initialize();
        m_oActiveParticles.InsertTail(node);
        return static_cast<AAvoidanceBeconParticles*>(node->m_pParticles);
    }
    return 0;
}

AMusterPulseParticles* AParticleSystem::CreateMusterPulseParticles()
{
    if (m_aoFreeParticles[PARTICLES_MUSTERPULSE].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_MUSTERPULSE].RemoveHead();
        AMusterPulseParticles* particles = static_cast<AMusterPulseParticles*>(node->m_pParticles);
        m_oActiveParticles.InsertTail(node);
        return particles;
    }
    return 0;
}

ARopeParticles* AParticleSystem::CreateRopeParticles()
{
    if (m_aoFreeParticles[PARTICLES_ROPE].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_ROPE].RemoveHead();
        ARopeParticles* particles = static_cast<ARopeParticles*>(node->m_pParticles);
        particles->SetNumParticles(1);
        particles->SetMaterial(MATERIAL_ROPE);
        m_oActiveParticles.InsertTail(node);
        return particles;
    }
    return 0;
}

ALensFlareParticles* AParticleSystem::CreateLensFlareParticles()
{
    if (m_aoFreeParticles[PARTICLES_LENSFLARE].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_LENSFLARE].RemoveHead();
        node->m_pParticles->SetMaterial(MATERIAL_LFLARE2);
        node->m_pParticles->Initialize();
        m_oActiveParticles.InsertTail(node);
        return static_cast<ALensFlareParticles*>(node->m_pParticles);
    }
    return 0;
}

ALensFlareGroupParticles* AParticleSystem::CreateLensFlareGroupParticles()
{
    if (m_aoFreeParticles[PARTICLES_LENSFLAREGROUP].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_LENSFLAREGROUP].RemoveHead();
        node->m_pParticles->SetMaterial(MATERIAL_LFLARE2);
        node->m_pParticles->Initialize();
        m_oActiveParticles.InsertTail(node);
        return static_cast<ALensFlareGroupParticles*>(node->m_pParticles);
    }
    return 0;
}

ALensFlareLocatorParticles* AParticleSystem::CreateLensFlareLocatorParticles()
{
    if (m_aoFreeParticles[PARTICLES_LENSFLARELOCATOR].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_LENSFLARELOCATOR].RemoveHead();
        node->m_pParticles->SetMaterial(MATERIAL_LFLARE2);
        node->m_pParticles->Initialize();
        m_oActiveParticles.InsertTail(node);
        return static_cast<ALensFlareLocatorParticles*>(node->m_pParticles);
    }
    return 0;
}

AButterflyParticles* AParticleSystem::CreateButterflyParticles(const Toshi::TVector3& position)
{
    if (m_aoFreeParticles[PARTICLES_BUTTERFLY].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_BUTTERFLY].RemoveHead();
        node->m_pParticles->SetNumParticles(15);
        node->m_pParticles->SetPosition(position);
        node->m_pParticles->Initialize();
        m_oActiveParticles.InsertTail(node);
        return static_cast<AButterflyParticles*>(node->m_pParticles);
    }
    return 0;
}

AParticles* AParticleSystem::CreateParticles(const Toshi::TVector3& position)
{
    if (m_aoFreeParticles[PARTICLES_GENERIC].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_GENERIC].RemoveHead();
        node->m_pParticles->SetPosition(position);
        node->m_pParticles->Initialize();
        m_oActiveParticles.InsertTail(node);
        return node->m_pParticles;
    }
    return 0;
}

AFireDisasterParticles* AParticleSystem::CreateFireDisaster(const Toshi::TVector3& position)
{
    if (m_aoFreeParticles[PARTICLES_FIREDISASTER].Count() <= 0)
    {
        return 0;
    }
    AParticlesNode* node = m_aoFreeParticles[PARTICLES_FIREDISASTER].RemoveHead();
    node->m_pParticles->SetNumParticles(node->m_pParticles->GetMaxNumParticles());
    node->m_pParticles->SetMaterial(MATERIAL_FIRE);
    node->m_pParticles->SetPosition(position);
    node->m_pParticles->vf11(0.1f, 5.5f);
    node->m_pParticles->Initialize();
    m_oActiveParticles.InsertTail(node);
    return static_cast<AFireDisasterParticles*>(node->m_pParticles);
}

ACloudParticles* AParticleSystem::CreateClouds(const Toshi::TVector3& position, float a, float b)
{
    if (m_aoFreeParticles[PARTICLES_CLOUDS].Count() <= 0)
    {
        return 0;
    }
    AParticlesNode* node = m_aoFreeParticles[PARTICLES_CLOUDS].RemoveHead();
    static_cast<ACloudParticles*>(node->m_pParticles)->m_pUnk6C = &position;
    static_cast<ACloudParticles*>(node->m_pParticles)->m_unk70 = -a;
    node->m_pParticles->Initialize();
    if (node->m_pParticles->vf14())
    {
        m_oPreSceneParticles.InsertTail(node);
    }
    else
    {
        m_oActiveParticles.InsertTail(node);
    }
    return static_cast<ACloudParticles*>(node->m_pParticles);
}

ALandModelParticles* AParticleSystem::CreateRatParticles(ARoadPoint* roadPoint, unsigned int count)
{
    if (m_aoFreeParticles[PARTICLES_RAT].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_RAT].RemoveHead();
        node->m_pParticles->SetNumParticles(count);
        static_cast<ALandModelParticles*>(node->m_pParticles)->f6ba020(roadPoint);
        node->m_pParticles->Initialize();
        m_oActiveParticles.InsertTail(node);
        return static_cast<ALandModelParticles*>(node->m_pParticles);
    }
    return 0;
}

ATornadoParticles* AParticleSystem::CreateTornadoParticles(AUnit* unit)
{
    if (m_aoFreeParticles[PARTICLES_TORNADO].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_TORNADO].RemoveHead();
        node->m_pParticles->SetNumParticles(50);
        node->m_pParticles->SetMaterial(MATERIAL_TORN128);
        static_cast<ATornadoParticles*>(node->m_pParticles)->f6cb440(unit);
        node->m_pParticles->Initialize();
        m_oActiveParticles.InsertTail(node);
        return static_cast<ATornadoParticles*>(node->m_pParticles);
    }
    return 0;
}

AElectricFenceParticles* AParticleSystem::CreateElectricFenceParticles(const Toshi::TVector3& position, ELECTRICFENCE kind, bool enabled)
{
    if (m_aoFreeParticles[PARTICLES_ELECTRICFENCE].Count() > 0)
    {
        AParticlesNode* node = m_aoFreeParticles[PARTICLES_ELECTRICFENCE].RemoveHead();
        node->m_pParticles->SetMaterial(MATERIAL_LFLARE2);
        node->m_pParticles->SetPosition(position);
        static_cast<AElectricFenceParticles*>(node->m_pParticles)->m_bUnk20 = enabled;
        static_cast<AElectricFenceParticles*>(node->m_pParticles)->f6b52c0(kind);
        node->m_pParticles->Initialize();
        m_oActiveParticles.InsertTail(node);
        return static_cast<AElectricFenceParticles*>(node->m_pParticles);
    }
    return 0;
}

AMistParticles* AParticleSystem::CreateMistParticles(const Toshi::TVector3& position, float a, float b, float c)
{
    if (m_aoFreeParticles[PARTICLES_MIST].Count() <= 0)
    {
        return 0;
    }
    AParticlesNode* node = m_aoFreeParticles[PARTICLES_MIST].RemoveHead();
    node->m_pParticles->SetNumParticles(20);
    node->m_pParticles->SetPosition(position);
    node->m_pParticles->SetMaterial(MATERIAL_SMOKE2);
    node->m_pParticles->vf11(1.3f, 13.496f);
    static_cast<AMistParticles*>(node->m_pParticles)->vf17(a, b, c);
    node->m_pParticles->Initialize();
    m_oActiveParticles.InsertTail(node);
    return static_cast<AMistParticles*>(node->m_pParticles);
}

ADebrisParticles* AParticleSystem::CreateDebris(const Toshi::TVector3& position, const Toshi::TVector3& a, const Toshi::TVector3& b, DEBRIS kind, const Toshi::TVector3& direction, float c)
{
    if (m_aoFreeParticles[PARTICLES_DEBRIS].Count() <= 0)
    {
        return 0;
    }
    AParticlesNode* node = m_aoFreeParticles[PARTICLES_DEBRIS].RemoveHead();
    node->m_pParticles->SetPosition(position);
    static_cast<ADebrisParticles*>(node->m_pParticles)->m_oUnk5C = a;
    static_cast<ADebrisParticles*>(node->m_pParticles)->m_oUnk68 = b;
    static_cast<ADebrisParticles*>(node->m_pParticles)->f6b3b00(kind);
    static_cast<ADebrisParticles*>(node->m_pParticles)->f6b3bb0(direction, c);
    node->m_pParticles->Initialize();
    m_oActiveParticles.InsertTail(node);
    return static_cast<ADebrisParticles*>(node->m_pParticles);
}

APuffCloudParticles* AParticleSystem::CreatePuffCloudParticles(const Toshi::TVector3& position, float a, bool enabled)
{
    if (m_aoFreeParticles[PARTICLES_PUFFCLOUD].Count() <= 0)
    {
        return 0;
    }
    AParticlesNode* node = m_aoFreeParticles[PARTICLES_PUFFCLOUD].RemoveHead();
    node->m_pParticles->SetPosition(position);
    node->m_pParticles->SetNumParticles(150);
    static_cast<APuffCloudParticles*>(node->m_pParticles)->f6c0b40(enabled);
    node->m_pParticles->Initialize();
    if (node->m_pParticles->vf14())
    {
        m_oPreSceneParticles.InsertTail(node);
    }
    else
    {
        m_oActiveParticles.InsertTail(node);
    }
    return static_cast<APuffCloudParticles*>(node->m_pParticles);
}

AParticleSystem::MATERIAL AParticleSystem::FindMaterial(const Toshi::TCString& name)
{
    for (int i = 0; i < NUM_MATERIAL_TEXTURES; i++)
    {
        if (name.Compare(sm_aszTexName[i], -1) == 0)
        {
            return static_cast<MATERIAL>(i);
        }
    }
    return MATERIAL_NONE;
}
