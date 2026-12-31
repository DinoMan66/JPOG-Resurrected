// AUnitHelicopter: destruction.
#include "AUnitHelicopter.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "ASoundManager.h"
#include "AParticleSystem.h"
#include "TNewDelete.h"
#include "AParticles.h"
#include "AAnimatableObject.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "AParkManager.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"
#include "ASteer.h"

extern AApplication g_oTheApp;

bool AUnitHelicopter::OnCreate()
{
    SetHashing(false);
    AVisibleUnit::OnCreate();
    AUnitFactoryUnitType* type = m_pTypeInfo;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString section = pool->Get("UnitSpecific");
    // A helicopter whose unit file gives no fuel tank, or a negative one, never runs out of fuel.
    if (type->GetUnitAttribute(m_fFuelTankSize, pool->Get("FuelTankSize"), section))
    {
        m_fDefaultFuelTankSize = m_fFuelTankSize;
        m_bInfiniteFuel = m_fFuelTankSize < 0.0f;
    }
    else
    {
        m_bInfiniteFuel = true;
    }
    RefillTank(-1.0f);
    if (!type->GetUnitAttribute(m_iMaxPassengers, pool->Get("MaxPassengers"), section))
    {
        m_iMaxPassengers = 0;
    }
    m_aoPassengers.Clear();

    // The rotor turns about its own locator, so keep the way from it back to the body.
    ALocator* rotor = m_pAnimatableObject->GetLocatorSet()->GetLocator(m_scoRotorLocatorName);
    m_pAnimatableObject->SetRender(true, false);
    Toshi::TVector3 translate;
    rotor->GetTranslate(translate);
    m_unkAC.Set(-translate.x, -translate.y, -translate.z);
    m_unkB8 = m_unkAC.Magnitude();
    m_pAnimatableObject->SetUpdateModel(false);
    m_pAnimatableObject->PlayAnim(static_cast<OBJECT_ANIM_STATES>(0x23), "Lp", true, false);
    m_oWeatherListener.Connect(&AParkManager::GetWeatherManager()->GetWeatherChangeEmitter(), this, OnWeatherChangedHandler, 0);
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    m_iOutsideSoundChannel = soundManager->PlaySound3D(0x2DA, GetSteer().GetPosition(), 0, 1.0f);
    UpdateWeatherFeatures();
    return true;
}

void AUnitHelicopter::OnDestroy()
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    if (m_iInsideSoundChannel >= 0)
    {
        soundManager->StopSound(m_iInsideSoundChannel);
    }
    if (m_iOutsideSoundChannel >= 0)
    {
        soundManager->StopSound(m_iOutsideSoundChannel);
    }
    if (m_pLightParticles)
    {
        g_oTheApp.GetRootTask()->GetParticleSystem()->StopParticles(m_pLightParticles);
        m_pLightParticles = 0;
    }
    AVisibleUnit::OnDestroy();
}
