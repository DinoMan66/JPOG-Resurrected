// AUnitVehicle: the particles of the wheels and of a burning vehicle.
#include "AUnitVehicle.h"
#include "AApplication.h"
#include "AGameController.h"
#include "ALocator.h"
#include "AParticles.h"
#include "AParticleSystem.h"
#include "ARootTask.h"
#include "ASteer.h"

extern AApplication g_oTheApp;

void AUnitVehicle::AddParticle(const Toshi::TVector3& position, AAnimParticleLibrary::AAnimParticleSetting* setting)
{
    AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem();
    ASplashParticles* particles = particleSystem->CreateSplashParticles(position, Toshi::TVector3::VEC_NEGY, setting->m_unk78, setting->m_unk7C,
                                                                        setting->m_unk74, setting->m_unk6C, setting->m_unk70, 1.0f);
    if (particles != 0)
    {
        setting->vf1(particles);
        particles->SetMaterial(AParticleSystem::MATERIAL_SPLASH);
    }
}

ASplashParticles* AUnitVehicle::CreateDustParticles(ALocator* locator)
{
    Toshi::TVector3 position;
    locator->GetTranslate(position);
    AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem();
    ASplashParticles* particles =
        particleSystem->CreateSplashParticles(position, Toshi::TVector3::VEC_NEGY, m_pDustSetting->m_unk78, m_pDustSetting->m_unk7C,
                                              m_pDustSetting->m_unk74, m_pDustSetting->m_unk6C, m_pDustSetting->m_unk70, 0.0f);
    if (particles != 0)
    {
        m_pDustSetting->vf1(particles);
        particles->SetMaterial(AParticleSystem::MATERIAL_SMOKE2);
        particles->vf27(this);
        particles->m_pLocator = locator;
        particles->vf29(true);
        particles->vf30(true);
        particles->vf20(1, 1.0f / m_pDustSetting->m_unk80);
    }
    return particles;
}

ASplashParticles* AUnitVehicle::CreateWaterParticles(ALocator* locator)
{
    Toshi::TVector3 position;
    locator->GetTranslate(position);
    AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem();
    ASplashParticles* particles =
        particleSystem->CreateSplashParticles(position, Toshi::TVector3::VEC_NEGY, m_pWaterSetting->m_unk78, m_pWaterSetting->m_unk7C,
                                              m_pWaterSetting->m_unk74, m_pWaterSetting->m_unk6C, m_pWaterSetting->m_unk70, 0.0f);
    if (particles != 0)
    {
        m_pWaterSetting->vf1(particles);
        particles->SetMaterial(AParticleSystem::MATERIAL_SPLASH);
        particles->vf27(this);
        particles->m_pLocator = locator;
        particles->vf29(true);
        particles->vf30(true);
        particles->m_unkBC = m_pDustSetting->m_unk3C;
        particles->m_unk4C = m_pDustSetting->m_unk80;
        particles->vf20(1, 1.0f / m_pDustSetting->m_unk80);
        particles->SetNumParticles(0);
    }
    return particles;
}

void AUnitVehicle::CreateSmokeParticles()
{
    g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem();
    AAnimParticleLibrary::AAnimParticleSetting* setting =
        g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->GetAnimParticleLibrary()->GetSetting("Explosion_Smoke");
    AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem();
    m_pSmokeSplash = particleSystem->CreateSplashParticles(GetSteer().GetPosition(), Toshi::TVector3::VEC_NEGY, setting->m_unk78, setting->m_unk7C,
                                                           setting->m_unk74, setting->m_unk6C, setting->m_unk70, 1.0f);
    if (m_pSmokeSplash != 0)
    {
        m_pSmokeSplash->SetMaterial(AParticleSystem::MATERIAL_SMOKE2);
        m_pSmokeSplash->SetNumParticles(setting->m_iNumParticles);
        m_pSmokeSplash->vf22(setting->m_afStartColour);
        m_pSmokeSplash->vf24(setting->m_afEndColour);
        m_pSmokeSplash->SetUnk4C(setting->m_unk80);
        m_pSmokeSplash->vf20(setting->m_unkB0, setting->m_unk84);
        m_pSmokeSplash->SetUnkC8(setting->m_unk48);
        m_pSmokeSplash->SetUnkC4(setting->m_unk44);
        m_pSmokeSplash->SetUnkC0(setting->m_unk40);
        m_pSmokeSplash->SetUnkBC(setting->m_unk80);
        m_pSmokeSplash->SetUnkBC(setting->m_unk80);
    }
}

void AUnitVehicle::CreateFireParticles()
{
    AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem();
    AAnimParticleLibrary::AAnimParticleSetting* setting =
        g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->GetAnimParticleLibrary()->GetSetting("Explosion_Fire");
    m_pFireParticles = particleSystem->CreateFireParticles(GetSteer().GetPosition());
    if (m_pFireParticles != 0)
    {
        m_pFireParticles->SetMaterial(AParticleSystem::MATERIAL_FIRE);
        m_pFireParticles->SetNumParticles(setting->m_iNumParticles);
        m_pFireParticles->SetStartColour(setting->m_afStartColour);
        m_pFireParticles->SetEndColour(setting->m_afEndColour);
        m_pFireParticles->SetUnk4C(setting->m_unk80);
    }
}
