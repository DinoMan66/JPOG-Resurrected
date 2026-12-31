// ARangerControllerList (SimJP.exe)
#include "AParkManager.h"
#include "ASaveData.h"
#include "AWeatherManager.h"
#include "AFeatureInfo.h"
#include "TSystem.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AActualStaffController.h"
#include "AUnitHelicopterCommon.h"
#include "AUnitManager.h"
#include "AUnitBuilding.h"
#include "AAirSteer.h"

extern AApplication g_oTheApp;

void __stdcall ARangerControllerList::InitialiseStatic()
{
}

void __stdcall ARangerControllerList::DeinitialiseStatic()
{
}

float ARangerControllerList::CalculatePriorityModifier(AActualStaffController* controller, AUnit* unit) const
{
    return 1.0f;
}

int ARangerControllerList::CalculateBasePriority(const AUnit* unit, AServiceTarget::TargetType type) const
{
    return 100;
}

ARangerControllerList::ARangerControllerList()
    : AActualStaffControllerList(40, false)
{
    m_bLureDropEnabled = false;
    for (int i = 0; i < UPGRADE_HEAL; ++i)
    {
        m_abHaveUpgrade[i] = false;
    }
    m_abHaveUpgrade[UPGRADE_AUTO_PILOT] = false;
    m_abHaveUpgrade[UPGRADE_HEAL] = true;
    m_abHaveUpgrade[UPGRADE_LURE] = true;
}

ARangerControllerList::~ARangerControllerList()
{
}

bool ARangerControllerList::Serialise(ASaveData& data)
{
    AActualStaffControllerList::Serialise(data);
    data.PutValue("LureDropEnabled", m_bLureDropEnabled);
    data.PutValue("HaveUpgradeCount", NUM_UPGRADES);
    for (int i = 0; i < NUM_UPGRADES; i++)
        data.PutValue(ms_coUpgradeName[i], m_abHaveUpgrade[i]);
    return true;
}

// Older saves hold fewer upgrades; the ones they lack are cleared.
bool ARangerControllerList::Deserialise(ASaveData& data)
{
    AActualStaffControllerList::Deserialise(data);
    data.GetValue("LureDropEnabled", m_bLureDropEnabled);
    int upgradeCount;
    data.GetValue("HaveUpgradeCount", upgradeCount);
    int i;
    for (i = 0; i < upgradeCount; i++)
        data.GetValue(ms_coUpgradeName[i], m_abHaveUpgrade[i]);
    for (i = upgradeCount; i < NUM_UPGRADES; i++)
        m_abHaveUpgrade[i] = false;
    return true;
}

// Rangers are kept in during a tornado, and in heavy rain unless their vehicles have the gyro stabiliser
bool ARangerControllerList::IsBadWeather() const
{
    AWeatherManager::WEATHERTYPE weather = AParkManager::GetWeatherManager()->GetCurrentWeather();
    bool tornado = weather == AWeatherManager::WEATHER_TORNADO;
    bool heavyRain = false;
    if (weather == AWeatherManager::WEATHER_HEAVYRAIN)
    {
        heavyRain = !m_abHaveUpgrade[UPGRADE_GYRO_STABILISER];
    }
    return tornado || heavyRain;
}

void ARangerControllerList::StaffAdded()
{
    AActualStaffControllerList::StaffAdded();
    if (!m_bLureDropEnabled)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        static Toshi::TPCString herbivoreLure = pool->Get("lurehrb");
        static Toshi::TPCString carnivoreLure = pool->Get("lurecrn");
        m_bLureDropEnabled = true;
        AFeatureInfo* features = g_oTheApp.GetRootTask()->GetFeatureInfo();
        features->SetFeatureAvailable(herbivoreLure, true);
        features->SetFeatureAvailable(carnivoreLure, true);
    }
}

void ARangerControllerList::SetUpgrade(ARangerControllerList::Upgrade upgrade, bool enable)
{
    if (m_abHaveUpgrade[upgrade] != enable)
    {
        m_abHaveUpgrade[upgrade] = enable;
        for (int i = 0; i < m_iMaxControllers; i++)
        {
            AActualStaffController* controller = m_apControllers[i];
            if (controller)
            {
                for (int j = 0; j < controller->GetNumStaff(); j++)
                {
                    AUnitHelicopterCommon* helicopter = static_cast<AUnitHelicopterCommon*>(controller->GetStaff(j));
                    if (helicopter)
                    {
                        helicopter->SetUpgradeEnable(upgrade, enable);
                    }
                }
            }
        }
    }
}

void ARangerControllerList::StaffRemoved()
{
    AActualStaffControllerList::StaffRemoved();
    if (m_iTotalNumStaff <= 0 && m_bLureDropEnabled)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        static Toshi::TPCString herbivoreLure = pool->Get("lurehrb");
        static Toshi::TPCString carnivoreLure = pool->Get("lurecrn");
        m_bLureDropEnabled = false;
        AFeatureInfo* features = g_oTheApp.GetRootTask()->GetFeatureInfo();
        features->SetFeatureAvailable(herbivoreLure, false);
        features->SetFeatureAvailable(carnivoreLure, false);
    }
}

AUnit* ARangerControllerList::CreateNewStaffAux(AActualStaffController* controller)
{
    AUnitBuilding* depot = static_cast<AUnitBuilding*>(controller->GetOwner());
    Toshi::TVector3 depotPosition = depot->GetSteer().GetPosition();
    Toshi::TVector3 position;
    Toshi::TVector3 facing;
    AUnitHelicopterCommon* helicopter = static_cast<AUnitHelicopterCommon*>(AUnitManager::GetUnitManager()->CreateUnit("rgrcopt", position, facing));
    depot->GetHelipadPosition(position, facing, 0);
    helicopter->GetSteer().SetPosition(position);
    helicopter->GetSteer().SetFacing(facing);
    helicopter->SetDepot(depot);
    helicopter->CmdReturnToDepot(0);
    return helicopter;
}
