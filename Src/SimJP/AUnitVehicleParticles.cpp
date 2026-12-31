// AUnitVehicle: the particles of the wheels and of a burning vehicle.
#include "AUnitVehicle.h"
#include "AAnimatableObject.h"
#include "AAnimParticleLibrary.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "ASteer.h"
#include "AUnitFactoryUnitType.h"
#include "TVector.h"
#include "TSystem.h"
#include "AApplication.h"
#include "AGameController.h"
#include "ALocator.h"
#include "AParticles.h"
#include "AParticleSystem.h"
#include "ARootTask.h"
#include "ASteer.h"
#include "AWeatherManager.h"
#include "AParkManager.h"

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

// The lights are only on in rain and in a storm, and never on a wreck
bool AUnitVehicle::OnCreate()
{
    AVisibleUnit::OnCreate();
    Toshi::TVector3 position(10.0f, 0.0f, 10.0f);
    m_pSteer->SetPosition(position);
    Toshi::TCString locatorName;
    locatorName = "PointFL";
    m_unkA8 = m_pAnimatableObject->GetLocatorSet()->GetLocator(locatorName);
    locatorName = "PointFR";
    m_pVisitorAttachPoint = m_pAnimatableObject->GetLocatorSet()->GetLocator(locatorName);
    locatorName = "PointRR";
    m_unkAC = m_pAnimatableObject->GetLocatorSet()->GetLocator(locatorName);
    locatorName = "PointRL";
    m_unkB0 = m_pAnimatableObject->GetLocatorSet()->GetLocator(locatorName);
    m_apWheels[0] = LoadWheel(position);
    m_apWheels[1] = LoadWheel(position);
    m_apWheels[2] = LoadWheel(position);
    m_apWheels[3] = LoadWheel(position);
    m_apWheels[0]->SetVisible(true);
    m_apWheels[1]->SetVisible(true);
    m_apWheels[2]->SetVisible(true);
    m_apWheels[3]->SetVisible(true);
    m_apWheels[0]->GetAnimatableObject()->AttachToUnit(m_pAnimatableObject, m_pVisitorAttachPoint, 0);
    m_apWheels[1]->GetAnimatableObject()->AttachToUnit(m_pAnimatableObject, m_unkA8, 0);
    m_apWheels[2]->GetAnimatableObject()->AttachToUnit(m_pAnimatableObject, m_unkAC, 0);
    m_apWheels[3]->GetAnimatableObject()->AttachToUnit(m_pAnimatableObject, m_unkB0, 0);
    Toshi::TQuaternion rotation = Toshi::TQuaternion::IDENTITY;
    AAnimatableObject* object = m_pAnimatableObject;
    object->SetVisible(true);
    object->SetTranslateDirect(m_pSteer->GetPosition());
    object->SetQuatDirect(rotation);
    object->SetUpdateModel(false);

    AUnitFactoryUnitType* type = m_pTypeInfo;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString section = pool->Get("UnitSpecific");
    if (type->GetUnitAttribute(m_iNumFireParticles, pool->Get("NumFireParticles"), section) == false)
    {
        m_iNumFireParticles = 30;
    }
    if (type->GetUnitAttribute(m_iNumSmokeParticles, pool->Get("NumSmokeParticles"), section) == false)
    {
        m_iNumSmokeParticles = 40;
    }
    // The file's value is read, then replaced.
    type->GetUnitAttribute(m_iNumSmoulderParticles, pool->Get("NumSmoulderParticles"), section);
    m_iNumSmoulderParticles = 20;
    ResetJeep();
    RepairJeep();
    m_pDustSetting = g_oTheApp.GetRootTask()->GetParticleSystem()->GetAnimParticleLibrary()->GetSetting("Jeep_Dust");
    m_pWaterSetting = g_oTheApp.GetRootTask()->GetParticleSystem()->GetAnimParticleLibrary()->GetSetting("Medium_Splash");
    return true;
}

void AUnitVehicle::SetRender(bool render)
{
    AVisibleUnit::SetRender(render);
    if (render == true)
    {
        if (m_pAnimatableObject)
        {
            AWeatherManager::WEATHERTYPE weather = AParkManager::GetWeatherManager()->GetCurrentWeather();
            if ((weather == 1 || weather == 2) && IsUnitDead() != true && m_iInactiveReason != 1)
            {
                if (m_pParticles == 0 && !IsUnitDead())
                {
                    m_pParticles = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->CreateLensFlareLocatorParticles();
                    if (m_pParticles != 0)
                    {
                        m_pParticles->SetPosition(GetSteer().GetPosition());
                        m_pParticles->vf18(this);
                        m_pParticles->FadeIn(5.0f);
                    }
                }
            }
            else if (m_pParticles != 0)
            {
                m_pParticles->FadeOut(5.0f);
                m_pParticles = 0;
            }
        }
    }
    else if (m_pParticles != 0)
    {
        m_pParticles->FadeOut(2.0f);
        m_pParticles = 0;
    }
}
