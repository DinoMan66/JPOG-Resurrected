// ACheatActivator: watches the input for cheat codes.
#include "ACheatActivator.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ADinoList.h"
#include "ADNAManager.h"
#include "AFossilHuntManager.h"
#include "AMission.h"
#include "AMissionController.h"
#include "AParkInfo.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "AResearchManager.h"
#include "ARoadNetwork.h"
#include "ARootTask.h"
#include "AUnitDinosaur.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "AVisBalloonComponent.h"
#include "AVisitorInterface.h"
#include "AWallManager.h"
#include "AWeatherManager.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ACheatActivator)

void ACheatActivator::ResetCheatCodeInput()
{
    m_oCommands.m_iCodeLength = 0;
    m_oCommands.m_iCodeStep = 0;
}

bool ACheatActivator::IsCheatActive(ACheatActivator::Cheats cheat)
{
    return m_abCheatActive[cheat];
}

void ACheatActivator::ActivateCheat(Cheats cheat)
{
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    Toshi::TNodeList<AUnit>::Iterator it = units.Begin();
    AUnit* end = units.End();
    switch (cheat)
    {
    case 0:
        AParkManager::GetWeatherManager()->SetCheat(AWeatherManager::WEATHERCHEAT_NORMAL);
        break;
    case 1:
        AParkManager::GetWeatherManager()->SetCheat(AWeatherManager::WEATHERCHEAT_RAIN);
        break;
    case 2:
        AParkManager::GetWeatherManager()->SetCheat(AWeatherManager::WEATHERCHEAT_HEATWAVE);
        break;
    case 3:
        AParkManager::GetWeatherManager()->SetCheat(AWeatherManager::WEATHERCHEAT_NO_TORNADO);
        break;
    case 4:
        AParkManager::GetWeatherManager()->SetWeather(AWeatherManager::WEATHER_TORNADO);
        break;
    case 5:
        AParkManager::GetPlayerInfo()->CheatGiveMoney(10000);
        break;
    case 6:
        AParkManager::GetPlayerInfo()->CheatGiveMoney(250000);
        break;
    case 7:
        AParkManager::GetPlayerInfo()->SetInitialMoney(0);
        break;
    case 8:
        AParkManager::GetResearchManager()->CheatGiveAllResearch();
        break;
    case 9:
        AParkManager::GetDNAManager()->GetDinoList()->CheatGiveValidFullDNA();
        break;
    case 10:
        for (; it != end; ++it)
        {
            if (!(it->GetUnitFlags() & AUnit::UNITFLAG_DYING) && (it->GetUnitFlags() & AUnit::UNITFLAG_DINOSAUR))
            {
                it->HurtUnit(AUnit::DAMAGE_INFINITE, static_cast<AUnit::UnitHurtType>(0), 0);
            }
        }
        break;
    case 11:
        m_abCheatActive[cheat] = true;
        break;
    case 12:
        for (; it != end; ++it)
        {
            if (!(it->GetUnitFlags() & AUnit::UNITFLAG_DYING) && (it->GetUnitFlags() & AUnit::UNITFLAG_DINOSAUR) && !it->IsUnitDead())
            {
                it->MakeSick(g_oTheApp.GetRootTask()->GetRandom().GetInt(1, 7), 1.0f);
            }
        }
        break;
    case 13:
        AParkManager::GetDNAManager()->GetDinoList()->CheatGiveValidInitialDNA();
        break;
    case 14:
        m_abCheatActive[cheat] = true;
        break;
    case 15:
        for (; it != end; ++it)
        {
            if (!(it->GetUnitFlags() & AUnit::UNITFLAG_DYING) && (it->GetUnitFlags() & AUnit::UNITFLAG_DINOSAUR) && !it->IsUnitDead() &&
                static_cast<AUnitDinosaur*>(it.Get())->IsCarnivore())
            {
                static_cast<AUnitDinosaur*>(it.Get())->MakeStressed();
            }
        }
        break;
    case 16:
        m_abCheatActive[cheat] = true;
        break;
    case 17:
        AParkManager::GetWallManager()->SetAllSizes(static_cast<AWallManager::WALLSIZE>(0));
        break;
    case 18:
        AParkManager::GetWallManager()->SetAllSizes(static_cast<AWallManager::WALLSIZE>(2));
        break;
    case 19:
        AParkManager::GetWallManager()->SafeDestroyAllPosts();
        break;
    case 20:
        AParkManager::GetRoadNetwork()->SafeDestroyRoads();
        break;
    case 21:
        AParkManager::GetParkInfo()->ToggleCheatNoFatalityCost();
        break;
    case 22:
        for (; it != end; ++it)
        {
            if (!(it->GetUnitFlags() & AUnit::UNITFLAG_DYING) && (it->GetUnitFlags() & AUnit::UNITFLAG_VISITOR) && !it->GetCurrentlyInsideBuilding())
            {
                it->UnitExitPark();
            }
        }
        break;
    case 23:
        for (; it != end; ++it)
        {
            if (!(it->GetUnitFlags() & AUnit::UNITFLAG_DYING) && (it->GetUnitFlags() & AUnit::UNITFLAG_VISITOR) && !it->IsUnitDead())
            {
                static_cast<AVisitorInterface*>(it.Get())->SetVisitorDrive(static_cast<AVisitorInterface::VisitorDrive>(4), 1.0f, static_cast<AVisitorData::VisitorThoughts>(0));
            }
        }
        break;
    case 24:
        for (; it != end; ++it)
        {
            if (!(it->GetUnitFlags() & AUnit::UNITFLAG_DYING) && (it->GetUnitFlags() & AUnit::UNITFLAG_VISITOR))
            {
                it->HurtUnit(AUnit::DAMAGE_INFINITE, static_cast<AUnit::UnitHurtType>(0), 0);
            }
        }
        break;
    case 25:
        AParkManager::GetParkInfo()->ForceModifyEsat(0.2f);
        break;
    case 26:
        AParkManager::GetParkInfo()->ForceSetEsat(0.601f);
        break;
    case 27:
        AParkManager::GetDNAManager()->UpdateFossilMarket(8);
        break;
    case 28:
        AParkManager::GetFossilHuntManager()->ForceStatusOpen();
        break;
    case 29:
    {
        Toshi::TPCString balloonRide = Toshi::TSystem::GetCStringPool()->Get("bllnride");
        for (; it != end; ++it)
        {
            AUnit* unit = it.Get();
            if (unit && !(unit->GetUnitFlags() & AUnit::UNITFLAG_DYING))
            {
                if (unit->GetUnitFlags() & AUnit::UNITFLAG_VEHICLE)
                {
                    unit->HurtUnit(AUnit::DAMAGE_INFINITE, static_cast<AUnit::UnitHurtType>(0), 0);
                }
                else if (unit->GetTypeInfo()->m_oTypeName == balloonRide)
                {
                    const AUnitComponent* component = static_cast<const AVisibleUnit*>(unit)->GetComponentExactly(AVisBalloonComponent::m_sClass);
                    if (component)
                    {
                        const_cast<AVisBalloonComponent*>(static_cast<const AVisBalloonComponent*>(component))->SetTimeUntilCrash(1.0f);
                    }
                }
            }
        }
        break;
    }
    case 30:
        AMiniGameController::ToggleCheatVehicleShootMode();
        break;
    case 32:
        AMissionController::GetInstance()->OpenAllMissions();
        break;
    }
}

void ACheatActivator::ResetActiveCheats()
{
    for (int i = 0; i < 33; i++)
    {
        m_abCheatActive[i] = false;
    }
}

bool __stdcall ACheatActivator::OnCheatPopupResponse(ACheatActivator* activator, AMessagePopupState* popup,
                                                      AMessagePopupState::ResponseEvent* event)
{
    activator->ActivateCheat(activator->m_ePendingCheat);
    return true;
}
