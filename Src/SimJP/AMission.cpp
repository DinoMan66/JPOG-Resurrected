// AMission: one mission and the script functions it offers.
#include "AParams.h"
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AMission.h"
#include "AMissionFSM.h"
#include "APhotoAlbum.h"
#include "AMissionController.h"
#include "AVisBalloonComponent.h"
#include "APhotoAlbum.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "ATriggerManager.h"
#include "ATrigger.h"
#include "AParkInfo.h"
#include "AStateClasses.h"
#include "AGUISystem.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "TNewDelete.h"
#include "AParkEventSystem.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AFossilHuntManager.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntGroundSet.h"
#include "ACheatActivator.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "ALocale.h"
#include "AOptions.h"
#include "APhotoAnalyser.h"
#include "AParkStatistics.h"
#include "AFeatureInfo.h"
#include "AMusterTrigger.h"
#include "AResearchItem.h"
#include "ADialogClasses.h"
#include "AToolbarHudElement.h"
#include "AGUIMenuItem.h"
#include "PGUIMenuBar.h"
#include "AUnitBuilding.h"
#include "AUnitDinosaur.h"
#include "AUnitStaff.h"
#include "AVisitorInterface.h"
#include "AHatcheryComponent.h"
#include "AAvoidBeaconComponent.h"
#include "ADinoLureComponent.h"
#include "AVisSafariComponent.h"
#include "AVisRideComponent.h"
#include "AUnitSelection.h"
#include "ADefaultState.h"
#include "AUnitInfoState.h"
#include "AUnitVehicle.h"
#include "AMiniGameState.h"
#include "ASoundManager.h"
#include "TSystem.h"
#include "AHeadOfficeDialogState.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AMission)

bool AMission::IsSerialiseable()
{
    return true;
}



AParam AMission::GetDinoCount(const AParams& params, AParams& result)
{
    int count = AParkManager::GetDNAManager()->GetDinoList()->GetDinoPop();
    return AParam(count);
}

AParam AMission::SetDinoLysineLevel(const AParams& params, AParams& result)
{
    bool success = true;
    return AParam(success);
}

AParam AMission::CheckDinoLysineLevels(const AParams& params, AParams& result)
{
    bool success = false;
    return AParam(success);
}

AParam AMission::SetDiseaseLevel(const AParams& params, AParams& result)
{
    bool success = true;
    return AParam(success);
}

AParam AMission::DinoHunted(const AParams& params, AParams& result)
{
    bool success = true;
    return AParam(success);
}

AParam AMission::MakeDinoEscape(const AParams& params, AParams& result)
{
    bool success = true;
    return AParam(success);
}

AParam AMission::GetCurrentFunds(const AParams& params, AParams& result)
{
    int funds = g_85004c->m_iMoney;
    return AParam(funds);
}

AParam AMission::GetParkRating(const AParams& params, AParams& result)
{
    float rating = static_cast<float>(g_850048->m_iCurrent10Rating) * 0.5f;
    return AParam(rating);
}

AParam AMission::GetCleanerCount(const AParams& params, AParams& result)
{
    int count = g_850030->GetCleanerControllerList()->m_iTotalNumStaff;
    return AParam(count);
}

AParam AMission::GetPhotosAvailable(const AParams& params, AParams& result)
{
    int maxPhotos = g_850044->m_iMaxPhotoCount;
    return AParam(maxPhotos - g_850044->PhotoCount());
}

AParam AMission::GetPhotosUsed(const AParams& params, AParams& result)
{
    int used = g_850044->PhotoCount();
    return AParam(used);
}

AParam AMission::GetTotalPhotoScore(const AParams& params, AParams& result)
{
    int score = g_850044->GetAccumulatedPhotoScores();
    return AParam(score);
}

AParam AMission::ResetPhotoAlbum(const AParams& params, AParams& result)
{
    g_850044->ResetAlbum(true);
    bool success = true;
    return AParam(success);
}

AParam AMission::SetMissionWon(const AParams& params, AParams& result)
{
    g_852e44->SetMissionComplete(-1, true);
    bool success = true;
    return AParam(success);
}

AParam AMission::RemoveGenericDestRadarTarget(const AParams& params, AParams& result)
{
    m_bHasRadarDestTarget = false;
    bool success = true;
    return AParam(success);
}

AParam AMission::ClearAllMiniGameParams(const AParams& params, AParams& result)
{
    g_85003c->ClearAllParams();
    bool success = true;
    return AParam(success);
}

AParam AMission::SendVisitors(const AParams& params, AParams& result)
{
    g_850048->m_fNextArrivalTime = 0.0f;
    bool success = true;
    return AParam(success);
}

AParam AMission::FencesUpgraded(const AParams& params, AParams& result)
{
    bool upgraded = g_850460;
    return AParam(upgraded);
}

AParam AMission::TreesPlanted(const AParams& params, AParams& result)
{
    bool planted = g_84e550;
    return AParam(planted);
}

AParam AMission::GetIngenCEO(const AParams& params, AParams& result)
{
    int ceo = g_850050->GetCurrentCEO();
    return AParam(ceo);
}

AParam AMission::GetVisitorCount(const AParams& params, AParams& result)
{
    int count = g_850048->m_uiVisitorPopulation;
    return AParam(count);
}

AParam AMission::GetEscapedDinoCount(const AParams& params, AParams& result)
{
    int count = 0;
    return AParam(count);
}

AParam AMission::IsDisplayingHelpDialog(const AParams& params, AParams& result)
{
    bool displaying = (m_uiFlags & 1) != 0 ? true : false;
    return AParam(displaying);
}

bool AMission::IsVictorious()
{
    if (m_pState != m_pFSM->m_pFinalState)
    {
        return false;
    }
    return true;
}

AParam AMission::HasMiniGameEnded(const AParams&, AParams&)
{
    if ((m_uiFlags & 0x8) != 0)
    {
        m_uiFlags &= ~0x8;
        return AParam(true);
    }
    return AParam(false);
}

AParam AMission::HasSafariJeepReturned(const AParams&, AParams&)
{
    if ((m_uiFlags & 0x4) != 0)
    {
        m_uiFlags &= ~0x4;
        return AParam(true);
    }
    return AParam(false);
}

AParam AMission::IsMiniGameUnitDestroyed(const AParams&, AParams&)
{
    if ((m_uiFlags & 0x10) != 0)
    {
        m_uiFlags &= ~0x10;
        return AParam(true);
    }
    return AParam(false);
}

AParam AMission::SetCurrentMiniGameParamList(const AParams& params, AParams&)
{
    m_iCurrentMiniGameParamList = params.GetParam(0).GetInt32();
    return AParam(true);
}

AParam AMission::OpenPark(const AParams& params, AParams&)
{
    AParkManager* parkManager = g_850030;
    if (params.NumParams() == 0 || params.GetParam(0).GetBool() == true)
    {
        parkManager->SetParkState(static_cast<AParkManager::ParkState>(2));
    }
    else
    {
        parkManager->SetParkState(static_cast<AParkManager::ParkState>(3));
    }
    return AParam(true);
}

AParam AMission::SetParkOpen(const AParams& params, AParams&)
{
    AParkManager* manager = g_850030;
    return AParam(manager->SetParkState(static_cast<AParkManager::ParkState>(params.GetParam(0).GetBool() ? 2 : 1)));
}

AParam AMission::SetEmergencyMode(const AParams& params, AParams&)
{
    if (params.GetParam(0).GetBool())
    {
        g_850030->SetParkState(static_cast<AParkManager::ParkState>(4));
        g_850030->StopParkEmergencySiren();
    }
    else
    {
        g_850030->SetParkState(static_cast<AParkManager::ParkState>(2));
    }
    return AParam(true);
}

AParam AMission::SendWeather(const AParams& params, AParams&)
{
    AWeatherManager* weatherManager = g_8500a0;
    weatherManager->SetWeather(static_cast<AWeatherManager::WEATHERTYPE>(params.GetParam(0).GetInt32()));
    return AParam(true);
}

AParam AMission::SetCPHIL(const AParams& params, AParams&)
{
    ACorporateInfo* corporateInfo = g_850050;
    corporateInfo->ForceSetCphil(params.GetParam(0).GetFloat());
    return AParam(true);
}

AParam AMission::SetDefaultMiniGameParamList(const AParams& params, AParams&)
{
    g_85003c->SetDefaultParamList(params.GetParam(0).GetInt32());
    return AParam(true);
}

AParam AMission::SetMaximumPhotos(const AParams& params, AParams&)
{
    APhotoAlbum* photoAlbum = g_850044;
    photoAlbum->m_iMaxPhotoCount = params.GetParam(0).GetInt32();
    return AParam(true);
}

AParam AMission::SetMiniGameParam(const AParams& params, AParams& result)
{
    g_85003c->SetParam(m_iCurrentMiniGameParamList, params, result);
    return AParam(true);
}

AParam AMission::AddMiniGameParam(const AParams& params, AParams& result)
{
    g_85003c->AddParam(m_iCurrentMiniGameParamList, params, result);
    return AParam(0);
}

AParam AMission::NumCompleteObjectives(const AParams&, AParams&)
{
    AMissionController* controller = g_852e44;
    int count = 0;
    for (int i = 0; i < controller->GetObjectiveCount(); i++)
    {
        if (controller->IsObjectiveComplete(i) == true)
        {
            count++;
        }
    }
    return AParam(count);
}

AParam AMission::GetObjectiveStatus(const AParams& params, AParams&)
{
    AMissionController* controller = g_852e44;
    return AParam(controller->IsObjectiveComplete(params.GetParam(0).GetInt32() - 1));
}

AParam AMission::LockCurrentWeather(const AParams& params, AParams&)
{
    g_8500a0->m_bWeatherLocked = params.GetParam(0).GetBool();
    return AParam(true);
}

AParam AMission::RemoveBuildingArrow(const AParams&, AParams&)
{
    m_pBuildingArrow->SetVisible(false);
    return AParam(true);
}

AParam AMission::HasMissionTimerElapsed(const AParams&, AParams&)
{
    return AParam(m_fMissionTimer <= g_850054->m_fTotalParkTime ? true : false);
}

AParam AMission::StartMissionTimer(const AParams& params, AParams&)
{
    float parkTime = g_850054->m_fTotalParkTime;
    m_fMissionTimer = parkTime + params.GetParam(0).GetFloat();
    return AParam(true);
}

AParam AMission::StartTimer(const AParams& params, AParams&)
{
    int timer = params.GetParam(0).GetInt32() - 1;
    m_afTimers[timer] = params.GetParam(1).GetFloat();
    return AParam(true);
}

AParam AMission::HasTimerElapsed(const AParams& params, AParams&)
{
    return AParam(m_afTimers[params.GetParam(0).GetInt32() - 1] <= 0.0f ? true : false);
}

AParam AMission::SetHintFlag(const AParams& params, AParams&)
{
    m_uiHintFlags |= params.GetParam(0).GetInt32();
    return AParam();
}

AParam AMission::SetObjectiveStatus(const AParams& params, AParams&)
{
    AMissionController* controller = g_852e44;
    controller->SetObjectiveStatus(params.GetParam(0).GetInt32() - 1, params.GetParam(1).GetBool());
    return AParam(true);
}

AParam AMission::TriggerConditionMet(const AParams& params, AParams&)
{
    ATrigger* trigger = g_850040->GetTriggerFromIndex(params.GetParam(0).GetInt32());
    bool met = false;
    if (trigger != 0)
    {
        met = trigger->IsTriggered();
    }
    return AParam(met);
}

AParam AMission::SetAreaTriggerColour(const AParams& params, AParams&)
{
    g_850040->GetTriggerFromIndex(params.GetParam(0).GetInt32());
    return AParam(0);
}

AParam AMission::GetVisitorSatisfaction(const AParams& params, AParams&)
{
    float satisfaction = 0.0f;
    AParkInfo* parkInfo = g_850048;
    if (params.GetParam(0).GetInt32() == 0)
    {
        satisfaction = parkInfo->m_fCurrentESAT;
    }
    return AParam(satisfaction);
}

AParam AMission::GetParkMode(const AParams& params, AParams&)
{
    bool isMode = false;
    AParkManager* parkManager = g_850030;
    int mode = params.GetParam(0).GetInt32();
    if (mode == 0)
    {
        if (parkManager->GetParkState() == 2)
        {
            isMode = true;
        }
    }
    else if (mode == 1)
    {
        if (parkManager->GetParkState() == 4)
        {
            isMode = true;
        }
    }
    return AParam(isMode);
}

bool AMission::HasCompletedPhotoRequirements()
{
    return g_850044->HasMetRequirements();
}

bool AMission::AddPhotoRequirementDinosaurInState(const Toshi::TCString& name, const Toshi::TCString& state,
                                                  const int& count)
{
    g_850044->AddPhotoObjective(name, state, count);
    return true;
}

bool AMission::AddPhotoRequirementDinosaur(const Toshi::TCString& name, const int& count)
{
    g_850044->AddPhotoObjective(name, count);
    return true;
}

AParam AMission::RemoveAllMailMessages(const AParams&, AParams&)
{
    g_oApplication.GetRootTask()->GetGameController()->GetParkManager()->GetParkEventSystem()->RemoveAllEvents();
    return AParam(true);
}

// The internal action functions run a parameter setter and report success; its own result is not used
AParam AMission::SysInternalObjParamFn(const AParams& params, AParams& result)
{
    SetObjectiveParameters(params, result);
    return AParam(true);
}

AParam AMission::SysInternalMisParamFn(const AParams& params, AParams& result)
{
    SetMissionParameters(params, result);
    return AParam(true);
}

AParam AMission::SysInternalGetParamOneFn(const AParams& params, AParams&)
{
    return params.GetParam(0);
}

// The callbacks below record what happened in the mission flags; m_uiFlags bits are not named yet
bool __stdcall AMission::OnTransitionEnd(AMission* mission, ADissolveState*, ADissolveState::ADissolveEvent* event)
{
    if ((mission->m_uiFlags & 0x20) != 0 && event->m_iType == 2)
    {
        mission->m_uiFlags = (mission->m_uiFlags & ~0x20) | 0x40;
    }
    return true;
}

bool __stdcall AMission::OnCloseGameDialog(AMission* mission, AGameDialog*, AGameDialog::DialogEvent* event)
{
    if (event->m_iType == 1 && (mission->m_uiFlags & 1) != 0)
    {
        mission->m_uiFlags = (mission->m_uiFlags & ~1) | 2;
    }
    return true;
}

bool __stdcall AMission::OnDissolveEnd(AMission* mission, ADissolveState*, ADissolveState::ADissolveEvent* event)
{
    if (event->m_iType == 2)
    {
        mission->m_uiFlags = (mission->m_uiFlags & ~0x80) | 0x100;
    }
    return true;
}

bool __stdcall AMission::OnSteerEvent(AMission* mission, ASteer*, ASteer::SteerEvent* event)
{
    if (event->m_iType == 0)
    {
        mission->m_uiFlags |= 4;
    }
    else if (event->m_iType == 1)
    {
        mission->m_uiFlags |= 0x10;
    }
    return true;
}

AParam AMission::GetVisitorFatalities(const AParams& params, AParams& result)
{
    PPropertyValue value;
    AParkManager::GetParkInfo()->GetVisFatalityTotal(value);
    int fatalities = value.GetInteger();
    return AParam(fatalities);
}

// Forgets which unit types the player has selected
AParam AMission::ClearUnitSelections(const AParams& params, AParams& result)
{
    Toshi::TNodeList<AUnitFactoryUnitType>& types = AUnitManager::GetUnitManager()->GetUnitFactory()->GetUnitList();
    for (Toshi::TNodeList<AUnitFactoryUnitType>::Iterator it = types.Begin(); it != Toshi::TNodeList<AUnitFactoryUnitType>::Iterator(types.End()); ++it)
    {
        it->ClearSelectedFlag();
    }
    return AParam(true);
}

AParam AMission::HideHint(const AParams& params, AParams& result)
{
    g_oApplication.GetRootTask()->GetGUISystem()->UnlockHintMessage();
    g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentHUDState().SetHintMessage(Toshi::TLString(), 0.0f);
    m_bHintShown = false;
    return AParam();
}

// The objectives are closed once the head office dialog is no longer the current game state
AParam AMission::ObjectivesClosed(const AParams& params, AParams& result)
{
    bool closed = true;
    if (g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().IsA(AHeadOfficeDialogState::m_sClass))
    {
        closed = false;
    }
    return AParam(closed);
}

AParam AMission::SysInternalSpawnMission(const AParams& params, AParams& result)
{
    g_oApplication.GetRootTask()->GetMissionController()->AddSubMission(params.GetParam(0).GetString().GetString(0));
    bool success = true;
    return AParam(success);
}

bool __stdcall AMission::OnMiniGameEvent(AMission* mission, AMiniGameState*, AMiniGameState::MiniGameEvent* event)
{
    if (event->m_iType == 1)
    {
        mission->m_uiFlags |= 8;
        mission->m_oMiniGameListener.Disconnect();
    }
    return true;
}

AParam AMission::DisableDinoComatose(const AParams&, AParams&)
{
    // cheat 14; the cheats' names are not known yet
    g_oApplication.GetRootTask()->GetGameController()->GetCheatActivator()->ActivateCheat(static_cast<ACheatActivator::Cheats>(14));
    return AParam(true);
}

AParam AMission::SetPhotoAnalyserParam(const AParams& params, AParams& result)
{
    AParkManager::GetPhotoAlbum()->GetPhotoAnalyser()->SetParam(params, result);
    return AParam(true);
}

bool AMission::IsPhotoRequirementMetDinosaur(const Toshi::TCString& name, const int&)
{
    int count;
    if (AParkManager::GetPhotoAlbum()->HasTakenPhotoOfDinosaurType(name, count, 0, -1))
    {
        return true;
    }
    return false;
}

bool AMission::IsPhotoRequirementMetDinosaurInState(const Toshi::TCString& name, const Toshi::TCString& state,
                                                    const int& count)
{
    int taken;
    if (AParkManager::GetPhotoAlbum()->HasTakenPhotoOfDinosaurType(name, state, taken) && taken >= count)
    {
        return true;
    }
    return false;
}

AParam AMission::SaveOptions(const AParams&, AParams&)
{
    g_oApplication.GetRootTask()->GetMissionController()->SerialiseOptions(*AOptions::GetOptions());
    g_oApplication.GetRootTask()->GetOptions()->SaveOptions();
    return AParam(true);
}

AParam AMission::EnableMissionTimer(const AParams& params, AParams&)
{
    bool enable = params.GetParam(0).GetBool();
    m_oMissionTimer.vf16(enable);
    m_oMissionTimer.SetVisible(enable);
    return AParam(true);
}

AParam AMission::GetCurrentProfit(const AParams&, AParams&)
{
    int profit = static_cast<int>(AParkManager::GetParkStats()->GetStatistic(static_cast<AParkStatistics::StatisticType>(32)).f5d56d0());
    return AParam(profit);
}

AParam AMission::SysInternalGetParamVarFn(const AParams& params, AParams& result)
{
    return result.GetParam(params.GetParam(0).GetInt32());
}

AParam AMission::IsFeatureAvailable(const AParams& params, AParams&)
{
    AFeatureInfo* featureInfo = g_oApplication.GetRootTask()->GetFeatureInfo();
    Toshi::TPCString feature = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString());
    return AParam(featureInfo->IsFeatureAvailable(feature));
}

AParam AMission::GetAllocatedFossilTeams(const AParams& params, AParams&)
{
    int teams = 0;
    Toshi::TPCString name = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString());
    AFossilHuntGround* ground = AParkManager::GetFossilHuntManager()->FindHuntingGround(name);
    if (ground)
    {
        teams = ground->GetTotalAllocatedTeams();
    }
    return AParam(teams);
}

AParam AMission::ShowObjectives(const AParams&, AParams&)
{
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    state.TransferControl(new AHeadOfficeDialogState("AHeadOfficeObjectivesDialog"));
    return AParam(true);
}

AParam AMission::EndMiniGame(const AParams&, AParams&)
{
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    if (state.IsA(AMiniGameState::m_sClass))
    {
        state.ReturnToState(ADefaultState::m_sClass);
        m_oMiniGameListener.Disconnect();
    }
    return AParam(true);
}

AParam AMission::UnlockMission(const AParams& params, AParams&)
{
    AMissionController* controller = AMissionController::GetInstance();
    Toshi::TCString fileName(params.GetParam(0).GetString());
    fileName.Concat(".mis", -1);
    int mission = controller->FindMissionForFilename(fileName);
    if (mission >= 0)
    {
        controller->SetMissionOpen(mission);
    }
    return AParam(true);
}

AParam AMission::FadeOutAndRespawnJeep(const AParams& params, AParams& result)
{
    if (AParkManager::GetParkManager()->IsPaused() == true || (m_uiFlags & 0x80))
    {
        return AParam(false);
    }
    if (m_uiFlags & 0x100)
    {
        ResetDeadJeeps(params, result);
        m_uiFlags &= ~0x100;
        m_oDissolveListener.Disconnect();
        return AParam(true);
    }
    m_uiFlags |= 0x80;
    AUnitVehicle* jeep = static_cast<AUnitVehicle*>(FindUnit(Toshi::TSystem::GetCStringPool()->Get("jeep")));
    m_pMiniGameUnit = jeep->m_oProxy;
    jeep->SetState_UserControlled();
    int list = -1;
    bool fadeIn = true;
    AMiniGameState* state = AParkManager::GetMiniGameController()->CreateMiniGame(jeep, AMiniGameController::MINIGAME_SAFARI, list, fadeIn);
    ADissolveState* dissolve = new ADissolveState(state, 1.0f, 0.75f, 0.0f);
    if (!ARootStateController::GetRootStateController()->GetCurrentGameState().IsExactly(ADefaultState::m_sClass))
    {
        ARootStateController::GetRootStateController()->ReturnToState(ADefaultState::m_sClass);
    }
    ARootStateController::GetRootStateController()->GetCurrentGameState().TransferControl(dissolve);
    m_oDissolveListener.Connect(&dissolve->GetDissolveEventEmitter(), this, OnDissolveEnd, 0);
    return AParam(false);
}

AMiniGameState* AMission::CreateMiniGame(eMiniGame miniGame, bool fadeIn)
{
    if (m_uiFlags & 1)
    {
        return 0;
    }
    m_oMiniGameListener.Disconnect();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AMiniGameState* state = 0;
    switch (miniGame)
    {
    case 0:
    case 2:
    {
        AUnit* ranger = FindUnit(pool->Get("rgrcopt"));
        if (!ranger)
        {
            return 0;
        }
        m_pMiniGameUnit = ranger->m_oProxy;
        ARootState& gameState = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
        if (gameState.IsA(AUnitInfoState::m_sClass))
        {
            gameState.RemoveSelf();
        }
        AMiniGameController* controller = AParkManager::GetMiniGameController();
        int list = -1;
        state = controller->CreateMiniGame(ranger, AMiniGameController::MINIGAME_RANGER_ATTACK, list, fadeIn);
        break;
    }
    case 1:
    {
        AUnitVehicle* jeep = static_cast<AUnitVehicle*>(FindUnit(pool->Get("jeep")));
        if (!jeep->IsOrderAllowed_Move())
        {
            return 0;
        }
        m_pMiniGameUnit = jeep->m_oProxy;
        jeep->SetState_UserControlled();
        AMiniGameController* controller = AParkManager::GetMiniGameController();
        int list = -1;
        state = controller->CreateMiniGame(jeep, AMiniGameController::MINIGAME_SAFARI, list, fadeIn);
        if (m_bHasRadarDestTarget == true)
        {
            state->SetGenericDestinationTarget(m_pRadarTarget);
        }
        break;
    }
    }
    return state;
}

AUnit* AMission::FindUnit(const Toshi::TPCString& type) const
{
    AUnit* found = 0;
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!it->IsDying() && it->GetTypeInfo()->GetTypeName().Compare(type) == 0)
        {
            found = it.Get();
            break;
        }
    }
    return found;
}

AParam AMission::ShowMiniGameLocaleMessageHint(const AParams& params, AParams& result)
{
    if (g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().IsA(AMiniGameState::m_sClass) == true)
    {
        ShowLocaleMessageHint(params, result);
    }
    return AParam(true);
}

// Dinosaur classes 2 and 3 are the carnivores, 0 and 1 the herbivores
AParam AMission::GetCarnivoreTypeCount(const AParams&, AParams&)
{
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    int numTypes = dinoList->GetNumDinoTypes();
    int count = 0;
    for (int i = 0; i < numTypes; i++)
    {
        ADinoConstants::DinoClass dinoClass = dinoList->GetDinoInfo(i)->GetDinoClass();
        if (dinoClass == 2 || dinoClass == 3)
        {
            count++;
        }
    }
    return AParam(count);
}

AParam AMission::GetHerbivoreTypeCount(const AParams&, AParams&)
{
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    int numTypes = dinoList->GetNumDinoTypes();
    int count = 0;
    for (int i = 0; i < numTypes; i++)
    {
        ADinoConstants::DinoClass dinoClass = dinoList->GetDinoInfo(i)->GetDinoClass();
        if (dinoClass == 0 || dinoClass == 1)
        {
            count++;
        }
    }
    return AParam(count);
}

AParam AMission::GetSpeciesCount(const AParams& params, AParams&)
{
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    int count = 0;
    int index = dinoList->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString()));
    if (index != -1)
    {
        count = dinoList->GetDinoInfo(index)->GetPopulation();
    }
    return AParam(count);
}

AParam AMission::GetDinoDNA(const AParams& params, AParams&)
{
    signed char dna = 0;
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    int index = dinoList->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString()));
    if (index != -1)
    {
        dna = dinoList->GetDinoInfo(index)->GetDNALevel();
    }
    return AParam(dna);
}

AParam AMission::ShowTutorialMessage(const AParams& params, AParams& result)
{
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    if (state.IsA(AModalDialogState::m_sClass) || state.IsA(AUnitInfoState::m_sClass))
    {
        return AParam(false);
    }
    return ShowTutorialMessageNow(params, result);
}

AParam AMission::ShowGameDialog(const AParams& params, AParams&)
{
    const Toshi::TClass* dialogClass = Toshi::TClass::Find(params.GetParam(0).GetString().GetString(0), 0);
    if (dialogClass)
    {
        AModalDialogState* state = new AModalDialogState(dialogClass);
        g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(state);
    }
    return AParam(true);
}

AParam AMission::SetFeatureAllowed(const AParams& params, AParams&)
{
    AFeatureInfo* featureInfo = g_oApplication.GetRootTask()->GetFeatureInfo();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString feature(params.GetParam(0).GetString());
    featureInfo->SetFeatureAllowed(pool->Get(feature), true);
    return AParam(true);
}

AParam AMission::SysInternalFeatureDisableFn(const AParams& params, AParams&)
{
    AFeatureInfo* featureInfo = g_oApplication.GetRootTask()->GetFeatureInfo();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString feature(params.GetParam(0).GetString());
    featureInfo->SetFeatureAllowed(pool->Get(feature), false);
    return AParam(true);
}

AParam AMission::SysInternalResearchDisableFn(const AParams& params, AParams&)
{
    AFeatureInfo* featureInfo = g_oApplication.GetRootTask()->GetFeatureInfo();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString feature(params.GetParam(0).GetString());
    featureInfo->SetFeatureAllowed(pool->Get(feature), false);
    return AParam(true);
}

AParam AMission::SysInternalMailDisableFn(const AParams& params, AParams&)
{
    AFeatureInfo* featureInfo = g_oApplication.GetRootTask()->GetFeatureInfo();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString feature(params.GetParam(0).GetString());
    featureInfo->SetFeatureAllowed(pool->Get(feature), false);
    return AParam(true);
}

AParam AMission::SysInternalFeatureEnableFn(const AParams& params, AParams&)
{
    AFeatureInfo* featureInfo = g_oApplication.GetRootTask()->GetFeatureInfo();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString name(params.GetParam(0).GetString());
    Toshi::TPCString feature = pool->Get(name);
    featureInfo->SetFeatureAllowed(feature, true);
    featureInfo->SetFeatureAvailable(feature, true);
    return AParam(true);
}

AParam AMission::IsCurrentSequence(const AParams& params, AParams&)
{
    bool current = false;
    ADNAItem* item = AParkManager::GetDNAManager()->GetSequenceItem();
    if (item)
    {
        Toshi::TPCString name = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString());
        const ADinoInfo* dinoInfo = AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(item->GetDinoIndex());
        if (dinoInfo && dinoInfo->GetTypeName().Compare(name) == 0)
        {
            current = true;
        }
    }
    return AParam(current);
}

AParam AMission::AccumulateStatistic(const AParams& params, AParams&)
{
    AParkStatistics* statistics = AParkManager::GetParkStats();
    statistics->AccumulateStatistic(static_cast<AParkStatistics::StatisticType>(params.GetParam(0).GetInt32()),
                                    params.GetParam(1).GetFloat());
    return AParam(true);
}

AParam AMission::SetStatistic(const AParams& params, AParams&)
{
    int type = params.GetParam(0).GetInt32();
    AParkManager::GetParkStats()->SetStatistic(static_cast<AParkStatistics::StatisticType>(type), params.GetParam(1).GetFloat());
    if (type == 6)      // the park's security rating
    {
        AParkManager::GetParkInfo()->SetAverageSec(params.GetParam(1).GetFloat());
    }
    return AParam(true);
}

AParam AMission::GetBuildingCount(const AParams& params, AParams&)
{
    int count = 0;
    AUnitManager* unitManager = AUnitManager::GetUnitManager();
    Toshi::TPCString type = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString());
    Toshi::TNodeList<AUnit>& units = unitManager->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (it->GetTypeInfo()->GetTypeName() == type)
        {
            count++;
        }
    }
    return AParam(count);
}

AParam AMission::RetrieveMiniGameUnitID(const AParams&, AParams&)
{
    // The original tests and casts the controller itself, not its current state, so the first branch is never taken
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    AUnit* unit;
    if (controller->IsA(AMiniGameState::m_sClass) == true)
    {
        unit = reinterpret_cast<AMiniGameState*>(controller)->GetOwner();
    }
    else
    {
        unit = AUnit::GetUnitFromProxy(m_pMiniGameUnit);
    }
    if (unit)
    {
        return AParam(static_cast<int>(unit->GetUID()));
    }
    return AParam(-1);
}

AParam AMission::SysInternalSystemActiveFn(const AParams& params, AParams&)
{
    int systems = params.GetParam(0).GetInt32();
    if (params.GetParam(1).GetBool())
    {
        g_oApplication.GetRootTask()->GetGameController()->EnableGameSystems(systems);
    }
    else
    {
        g_oApplication.GetRootTask()->GetGameController()->DisableGameSystems(systems);
    }
    return AParam(true);
}

AParam AMission::SysInternalFossilsEnableFn(const AParams& params, AParams&)
{
    Toshi::TPCString name = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString());
    AFossilHuntManager* fossilHuntManager = AParkManager::GetFossilHuntManager();
    AFossilHuntGround* ground = fossilHuntManager->FindHuntingGround(name);
    if (ground && !HasResumed())
    {
        ground->UnlockGround();
        AFossilHuntGroundSet* groundSet = fossilHuntManager->FindHuntingGroundSetForGround(ground);
        if (groundSet)
        {
            groundSet->UserChosen(ground);
        }
    }
    return AParam(true);
}

AParam AMission::ShowMissionIntro(const AParams& params, AParams&)
{
    AMissionController* controller = AMissionController::GetInstance();
    Toshi::TCString face;
    if (params.NumParams() > 0)
    {
        face = params.GetParam(0).GetString();
    }
    const Toshi::TLString& title = controller->GetCurMissionName();
    return AParam(DisplayFaceDialog(title, controller->GetCurMissionIntroMsg(), face, MISSIONDIALOG_INTRO));
}

AParam AMission::ShowMissionVictory(const AParams& params, AParams&)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AMissionController* controller = AMissionController::GetInstance();
    m_oMissionTimer.SetVisible(false);
    ARootStateController::GetRootStateController()->GetCurrentHUDState().SetHUD(static_cast<AGUIGameHUD::HUDComponents>(8));
    Toshi::TCString face;
    if (params.NumParams() > 0)
    {
        face = params.GetParam(0).GetString();
        if (params.NumParams() > 1)
        {
            return AParam(DisplayFaceDialog(Toshi::TLString(), locale->Get(params.GetParam(1).GetString()), face, MISSIONDIALOG_VICTORY));
        }
    }
    return AParam(DisplayFaceDialog(Toshi::TLString(), controller->GetCurMissionVictoryMsg(), face, MISSIONDIALOG_VICTORY));
}

AParam AMission::ShowMissionFailure(const AParams& params, AParams&)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AMissionController* controller = AMissionController::GetInstance();
    m_oMissionTimer.SetVisible(false);
    ARootStateController::GetRootStateController()->GetCurrentHUDState().SetHUD(static_cast<AGUIGameHUD::HUDComponents>(8));
    Toshi::TCString face;
    if (params.NumParams() > 0)
    {
        face = params.GetParam(0).GetString();
        if (params.NumParams() > 1)
        {
            return AParam(DisplayFaceDialog(Toshi::TLString(), locale->Get(params.GetParam(1).GetString()), face, MISSIONDIALOG_FAILURE));
        }
    }
    return AParam(DisplayFaceDialog(Toshi::TLString(), controller->GetCurMissionFailureMsg(), face, MISSIONDIALOG_FAILURE));
}

AParam AMission::SetMessageLocale(const AParams& params, AParams&)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TCString face;
    if (params.NumParams() > 2)
    {
        face = params.GetParam(2).GetString();
    }
    Toshi::TLString title(locale->Get(params.GetParam(0).GetString()));
    return AParam(DisplayFaceDialog(title, locale->Get(params.GetParam(1).GetString()), face, MISSIONDIALOG_MESSAGE));
}

AParam AMission::SetDinoDNA(const AParams& params, AParams&)
{
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    dinoList->SetDNA(Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString()), params.GetParam(1).GetInt32());
    return AParam(true);
}

AParam AMission::SetAllSpeciesDinoDNA(const AParams& params, AParams&)
{
    int dna = params.GetParam(0).GetInt32();
    ADinoList* dinoList = g_oApplication.GetRootTask()->GetGameController()->GetParkManager()->GetDNAManager()->GetDinoList();
    for (int i = 0; i < dinoList->GetNumDinoTypes(); i++)
    {
        dinoList->SetDNA(dinoList->GetDinoInfo(i)->GetTypeName(), dna);
    }
    return AParam(0);
}

AParam AMission::SetupRequiredSpecies(const AParams& params, AParams&)
{
    int species = 0;
    int set = params.GetParam(0).GetInt32();
    ADinoList* dinoList = g_oApplication.GetRootTask()->GetGameController()->GetParkManager()->GetDNAManager()->GetDinoList();
    for (int i = 0; i < dinoList->GetNumDinoTypes(); i++)
    {
        if (IsSpeciesInSet(set, dinoList->GetDinoInfo(i)))
        {
            species |= 1 << i;
        }
    }
    return AParam(species);
}

AParam AMission::SetAllCarnivoresHungry(const AParams&, AParams&)
{
    Toshi::TNodeList<AUnitProxyNode>& dinosaurs = AUnitManager::GetUnitManager()->GetTypeLookupList(AUnitManager::UNITLIST_DINOSAURS);
    for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = dinosaurs.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(dinosaurs.End()); ++it)
    {
        AUnitDinosaur* dinosaur = static_cast<AUnitDinosaur*>(it->GetUnit());
        if (dinosaur && dinosaur->IsCarnivore())
        {
            dinosaur->SetVar(0, 0.0f);
        }
    }
    return AParam(true);
}

AParam AMission::VaccinateAllDinosaurs(const AParams&, AParams&)
{
    Toshi::TNodeList<AUnitProxyNode>& dinosaurs = AUnitManager::GetUnitManager()->GetTypeLookupList(AUnitManager::UNITLIST_DINOSAURS);
    for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = dinosaurs.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(dinosaurs.End()); ++it)
    {
        AUnitDinosaur* dinosaur = static_cast<AUnitDinosaur*>(it->GetUnit());
        if (dinosaur)
        {
            for (unsigned int disease = 0; disease < 7; disease++)
            {
                dinosaur->Vaccinate(disease);
            }
            dinosaur->SetVar(10, 0.0f);
        }
    }
    return AParam(true);
}

AParam AMission::SetAllVisitorFlags(const AParams& params, AParams&)
{
    AVisitorInterface::VisitorFlags flags = static_cast<AVisitorInterface::VisitorFlags>(params.GetParam(0).GetInt32());
    bool set = params.GetParam(1).GetBool();
    Toshi::TNodeList<AUnitProxyNode>& visitors = AUnitManager::GetUnitManager()->GetTypeLookupList(AUnitManager::UNITLIST_VISITORS);
    for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = visitors.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(visitors.End()); ++it)
    {
        AVisitorInterface* visitor = static_cast<AVisitorInterface*>(it->GetUnit());
        if (visitor)
        {
            visitor->SetVisitorFlag(flags, set);
        }
    }
    return AParam();
}

AParam AMission::GetDinoTypeCount(const AParams& params, AParams&)
{
    int set = params.GetParam(0).GetInt32();
    int count = 0;
    Toshi::TNodeList<AUnitProxyNode>& dinosaurs = AUnitManager::GetUnitManager()->GetTypeLookupList(AUnitManager::UNITLIST_DINOSAURS);
    for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = dinosaurs.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(dinosaurs.End()); ++it)
    {
        AUnitDinosaur* dinosaur = static_cast<AUnitDinosaur*>(it->GetUnit());
        if (dinosaur && !dinosaur->IsUnitDead() && IsSpeciesInSet(set, dinosaur->GetDinoInfo()))
        {
            count++;
        }
    }
    return AParam(count);
}

AParam AMission::IsSedated(const AParams& params, AParams&)
{
    bool sedated = false;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString type(params.GetParam(0).GetString());
    Toshi::TNodeList<AUnitProxyNode>& dinosaurs = AUnitManager::GetUnitManager()->GetTypeLookupList(AUnitManager::UNITLIST_DINOSAURS);
    for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = dinosaurs.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(dinosaurs.End()); ++it)
    {
        AUnitDinosaur* dinosaur = static_cast<AUnitDinosaur*>(it->GetUnit());
        if (dinosaur && dinosaur->GetDinoInfo()->GetTypeName() == pool->Get(type) && dinosaur->GetCurrentDrive() == 4)
        {
            sedated = true;
            break;
        }
    }
    return AParam(sedated);
}

AParam AMission::IsCurrentResearch(const AParams& params, AParams&)
{
    bool current = false;
    AResearchItem* item = AParkManager::GetResearchManager()->GetCurrentResearch();
    Toshi::TPCString name = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString());
    if (item && item->GetName().Compare(name) == 0)
    {
        current = true;
    }
    return AParam(current);
}

AParam AMission::IsCurrentHunt(const AParams& params, AParams&)
{
    bool current = false;
    Toshi::TPCString name = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString());
    AFossilHuntGround* ground = AFossilHuntDialog::GetCurrentGround();
    if (ground && name.Compare(ground->GetName()) == 0)
    {
        current = true;
    }
    return AParam(current);
}

AParam AMission::ShowObjectiveTip(const AParams& params, AParams&)
{
    AGUISystem* guiSystem = g_oApplication.GetRootTask()->GetGUISystem();
    Toshi::TSystem::GetLocale();        // the original asks for the locale but does not use it
    if (!params.GetParam(1).GetBool())
    {
        guiSystem->UnlockHintMessage();
    }
    else
    {
        guiSystem->LockHintMessage(AMissionController::GetInstance()->GetObjectiveTip(params.GetParam(0).GetInt32() - 1));
    }
    return AParam(true);
}

AParam AMission::ShowObjectiveMessage(const AParams& params, AParams&)
{
    int objective = params.GetParam(0).GetInt32();
    int page = 1;
    if (params.NumParams() > 1)
    {
        page = params.GetParam(1).GetInt32();
    }
    AMissionController* controller = AMissionController::GetInstance();
    Toshi::TLString name(controller->GetObjectiveName(objective - 1));
    return AParam(DisplayDialog(name, controller->GetObjectiveDescription(objective - 1, page - 1)));
}

AParam AMission::UnitExists(const AParams& params, AParams&)
{
    Toshi::TPCString type = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString());
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (type.Compare(it->GetTypeInfo()->GetTypeName()) == 0)
        {
            return AParam(true);
        }
    }
    return AParam(false);
}

AParam AMission::SetRandomDinosToState(const AParams& params, AParams& result)
{
    int count = params.GetParam(2).GetInt32();
    for (int i = 0; i < count; i++)
    {
        SetRandomDinoToState(params, result);
    }
    return AParam(true);
}

AParam AMission::GetElapsedTime(const AParams& params, AParams&)
{
    float time = 0.0f;
    AParkTime* parkTime = AParkManager::GetParkTime();
    switch (params.GetParam(0).GetInt32())
    {
    case 0:
        time = parkTime->GetTotalParkTime();
        break;
    case 1:
        time = parkTime->GetTotalGameDays();
        break;
    case 2:
        time = parkTime->GetTotalGameWeeks();
        break;
    case 3:
        time = parkTime->GetTotalGameMonths();
        break;
    case 4:
        time = parkTime->GetTotalGameYears();
        break;
    }
    return AParam(time);
}

AParam AMission::NotCurrentGameState(const AParams& params, AParams&)
{
    const Toshi::TCString& stateName = params.GetParam(0).GetString();
    ARootState* state = &g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    if (state->IsExactly(ALostControllerState::m_sClass))
    {
        state = state->GetParent();
    }
    if (!state || !state->IsExactly(*Toshi::TClass::Find(stateName.GetString(0), 0)))
    {
        return AParam(true);
    }
    return AParam(false);
}

AParam AMission::GetDinoTypeCountInArea(const AParams& params, AParams&)
{
    int trigger = params.GetParam(0).GetInt32();
    Toshi::TPCString type = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(1).GetString());
    int count = 0;
    AMusterTrigger* musterTrigger = reinterpret_cast<AMusterTrigger*>(AParkManager::GetTriggerManager()->GetTriggerFromIndex(trigger));
    if (musterTrigger)
    {
        count = musterTrigger->GetDinoCount(type);
    }
    return AParam(count);
}

AParam AMission::SetAllSafariDepotsAutoSpawn(const AParams&, AParams&)
{
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!it->IsDying() && it->IsA(*Toshi::TClass::Find("AUnitSafariDepot", 0)))
        {
            AVisRideComponent* ride = static_cast<AVisRideComponent*>(static_cast<AVisibleUnit*>(it.Get())->GetComponent(AVisRideComponent::m_sClass));
            ride->SetStartRideWithoutVisitors(true);
        }
    }
    return AParam(true);
}

AParam AMission::RemoveRequirement(const AParams& params, AParams&)
{
    Toshi::TCString requirement(params.GetParam(0).GetString());
    if (requirement.CompareNoCase(sm_sPhotoOfDinosaur, -1) == 0)
    {
        AParkManager::GetPhotoAlbum()->RemovePhotoObjective(params.GetParam(1).GetString());
    }
    else if (requirement.CompareNoCase(sm_sPhotoOfDinosaurInState, -1) == 0)
    {
        AParkManager::GetPhotoAlbum()->RemovePhotoObjective(params.GetParam(1).GetString(), params.GetParam(2).GetString());
    }
    return AParam(true);
}

AParam AMission::SetObjectiveScore(const AParams& params, AParams& result)
{
    APhotoAlbum* photoAlbum = AParkManager::GetPhotoAlbum();
    photoAlbum->SetObjectiveScore(result.GetParam(params.GetParam(0).GetInt32()).GetInt32());
    return AParam(true);
}

AParam AMission::GetCamera(const AParams& params, AParams&)
{
    Toshi::TVector3 value;
    ACamera* camera = g_oApplication.GetRootTask()->GetCameraManager()->GetActiveCamera();
    if (params.GetParam(0).GetString().CompareNoCase("Pos", -1) == 0)
    {
        value = camera->GetPosition();
    }
    else if (params.GetParam(0).GetString().CompareNoCase("Rot", -1) == 0)
    {
        float angles[3];
        camera->GetOrientation().GetEulerXYZ(angles);
        value.Set(angles);
    }
    return AParam(value);
}

AParam AMission::UnitSelected(const AParams& params, AParams&)
{
    bool selected = false;
    Toshi::TCString name(params.GetParam(0).GetString());
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitFactory()->GetUnitType(pool->Get(name));
    if (type && type->BeenSelected() == true)
    {
        AUnitSelection* selection = AParkManager::GetUnitSelection();
        if (selection)
        {
            selection->SetSelectedUnit(static_cast<const AUnit*>(0));
        }
        selected = true;
    }
    return AParam(selected);
}

AParam AMission::StartMiniGame(const AParams& params, AParams&)
{
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    if (!controller->GetCurrentGameState().IsExactly(ADefaultState::m_sClass))
    {
        controller->ReturnToState(ADefaultState::m_sClass);
    }
    AMiniGameState* miniGame = CreateMiniGame(static_cast<eMiniGame>(params.GetParam(0).GetInt32()), false);
    controller->TransferControl(miniGame);
    return AParam(miniGame != 0);
}

AParam AMission::NumHatcheriesOperating(const AParams&, AParams&)
{
    int count = 0;
    AUnitManager* unitManager = AUnitManager::GetUnitManager();
    const Toshi::TClass* hatcheryClass = Toshi::TClass::Find("AUnitHatchery", &AUnitBuilding::m_sClass);
    Toshi::TNodeList<AUnit>& units = unitManager->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!it->IsDying() && it->IsBuilding() && it->IsExactly(*hatcheryClass))
        {
            AHatcheryComponent* hatchery = static_cast<AHatcheryComponent*>(static_cast<AVisibleUnit*>(it.Get())->GetComponent(AHatcheryComponent::m_sClass));
            if (hatchery->IsDinoProductionEnabled())
            {
                count++;
            }
        }
    }
    return AParam(count);
}

AParam AMission::NumBeaconsOperating(const AParams&, AParams&)
{
    int count = 0;
    AUnitManager* unitManager = AUnitManager::GetUnitManager();
    const Toshi::TClass* beaconClass = Toshi::TClass::Find("AUnitAvoidBeacon", &AUnitBuilding::m_sClass);
    Toshi::TNodeList<AUnit>& units = unitManager->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!it->IsDying() && it->IsBuilding() && it->IsExactly(*beaconClass))
        {
            AAvoidBeaconComponent* beacon = static_cast<AAvoidBeaconComponent*>(static_cast<AVisibleUnit*>(it.Get())->GetComponent(AAvoidBeaconComponent::m_sClass));
            if (!beacon->IsDamaged())
            {
                count++;
            }
        }
    }
    return AParam(count);
}

void AMission::ParamToString(const AParam& param, Toshi::TWString& text) const
{
    switch (param.GetType())
    {
    case PARAM_TYPE_INT:
        text.Format(L"%d", param.GetInt32());
        break;
    case PARAM_TYPE_FLOAT:
        text.Format(L"%f", param.GetFloat());
        break;
    case PARAM_TYPE_STRING:
        text = param.GetString();
        break;
    }
}

AParam AMission::SetMissionParameters(const AParams& params, AParams&)
{
    AMissionController* controller = AMissionController::GetInstance();
    PPropertyValue values[3];
    if (params.NumParams() > 0)
    {
        ParamToPropertyValue(params.GetParam(0), values[0]);
        if (params.NumParams() > 1)
        {
            ParamToPropertyValue(params.GetParam(1), values[1]);
            if (params.NumParams() > 2)
            {
                ParamToPropertyValue(params.GetParam(2), values[2]);
            }
        }
        controller->SetMissionParameters(params.NumParams(), values);
    }
    return AParam(true);
}

AParam AMission::GetStatistic(const AParams& params, AParams&)
{
    AParkStatistics* statistics = AParkManager::GetParkStats();
    Toshi::TCString name(params.GetParam(0).GetString());
    Toshi::TPCString pooledName = Toshi::TSystem::GetCStringPool()->Get(name);
    AParkStatistics::StatisticType type = statistics->FindStatisticType(pooledName);
    float value = -1.0f;
    if (type != AParkStatistics::NUM_STATISTICS)
    {
        if (params.GetParam(1).GetInt32() == 1)
        {
            value = statistics->GetStatistic(type).f5d56d0();
        }
    }
    return AParam(value);
}

AParam AMission::RemoveTornados(const AParams&, AParams&)
{
    AUnitManager* unitManager = AUnitManager::GetUnitManager();
    AUnit* tornado = 0;
    const Toshi::TClass* tornadoClass = Toshi::TClass::Find("AUnitTornado", 0);
    Toshi::TNodeList<AUnit>& units = unitManager->GetUnitList();
    // A tornado leaves the list when it is removed, so each one is removed after the iterator has moved on
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (tornado && !tornado->IsDying())
        {
            tornado->UnitExitPark();
            tornado = 0;
        }
        if (it.Get() && it->IsA(*tornadoClass) == true)
        {
            tornado = it.Get();
        }
    }
    if (tornado && !tornado->IsDying())
    {
        tornado->UnitExitPark();
    }
    return AParam(true);
}

AParam AMission::SetMessageModelessLocale(const AParams& params, AParams&)
{
    g_oApplication.GetRootTask()->GetGUISystem();       // the original asks for it but does not use it
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (!params.GetParam(0).GetBool())
    {
        g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(Toshi::TLString(), 0.0f);
    }
    else
    {
        g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(ALocale::FormatTags(locale->Get(params.GetParam(1).GetString())), 0.0f);
    }
    return AParam(true);
}

AParam AMission::SetMessageModelessLocaleFormat(const AParams& params, AParams& result)
{
    // the original asks for both but uses neither
    g_oApplication.GetRootTask()->GetGUISystem();
    Toshi::TSystem::GetLocale();
    Toshi::TLString message;
    FormatMessageA(0, params, result, message);
    g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(message, 0.0f);
    return AParam(true);
}

AParam AMission::ClearHintFlag(const AParams& params, AParams&)
{
    m_uiHintFlags &= ~params.GetParam(0).GetInt32();
    if (m_bHintShown && m_itCurrentHint.IsValid() && (m_uiHintFlags & m_itCurrentHint->m_iFlag) != 0)
    {
        AParams hintParams;
        AParams hintResult;
        ShowNextHint(hintParams, hintResult);
    }
    return AParam();
}

AParam AMission::SetUnitTypeSelectable(const AParams& params, AParams&)
{
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (it.Get() && !it->IsDying())
        {
            if (it->GetTypeInfo()->GetTypeName().GetCString().CompareNoCase(params.GetParam(0).GetString(), -1) == 0)
            {
                it->SetSelectable(params.GetParam(1).GetBool());
            }
        }
    }
    return AParam(true);
}

AParam AMission::GetSickDinoCount(const AParams&, AParams&)
{
    int count = 0;
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!it->IsDying() && it->IsDinosaur() == true && it->IsA(AActiveUnit::m_sClass) == true && it->IsSick())
        {
            count++;
        }
    }
    return AParam(count);
}

AParam AMission::GetEnragedDinoCount(const AParams&, AParams&)
{
    int count = 0;
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!it->IsDying() && it->IsDinosaur() == true && it->IsA(AActiveUnit::m_sClass) == true
            && static_cast<AActiveUnit*>(it.Get())->IsEnraged())
        {
            count++;
        }
    }
    return AParam(count);
}

AParam AMission::ForceLeavePark(const AParams& params, AParams& result)
{
    int uid = result.GetParam(params.GetParam(0).GetInt32()).GetInt32();
    AUnit* unit = AUnitManager::GetUnitManager()->UnitRetrieveByUID_TempPtr(uid);
    if (unit && unit->IsA(AVisitorInterface::m_sClass))
    {
        static_cast<AVisitorInterface*>(unit)->ForceLeavePark();
    }
    return AParam(0);
}

AParam AMission::IsUnitBeingRescued(const AParams& params, AParams& result)
{
    int uid = result.GetParam(params.GetParam(0).GetInt32()).GetInt32();
    AUnit* unit = AUnitManager::GetUnitManager()->UnitRetrieveByUID_TempPtr(uid);
    bool beingRescued = false;
    if (unit && unit->IsA(AVisitorInterface::m_sClass) && unit->IsBeingRescued())
    {
        beingRescued = true;
    }
    return AParam(beingRescued);
}

AParam AMission::IsUnitRescued(const AParams& params, AParams& result)
{
    int uid = result.GetParam(params.GetParam(0).GetInt32()).GetInt32();
    AUnit* unit = AUnitManager::GetUnitManager()->UnitRetrieveByUID_TempPtr(uid);
    bool rescued = false;
    if (unit && unit->IsA(AVisitorInterface::m_sClass) && unit->HasBeenRescued())
    {
        rescued = true;
    }
    return AParam(rescued);
}

AParam AMission::IsJeepAtDepot(const AParams& params, AParams& result)
{
    int uid = result.GetParam(params.GetParam(0).GetInt32()).GetInt32();
    AUnit* unit = AUnitManager::GetUnitManager()->UnitRetrieveByUID_TempPtr(uid);
    bool atDepot = false;
    if (unit && unit->IsA(AUnitBuilding::m_sClass))
    {
        AVisSafariComponent* safari = static_cast<AVisSafariComponent*>(static_cast<AVisibleUnit*>(unit)->GetComponent(AVisSafariComponent::m_sClass));
        if (safari->GetState() == AVisSafariComponent::SAFARISTATE_AT_DEPOT)
        {
            atDepot = true;
        }
    }
    return AParam(atDepot);
}

AParam AMission::IsJeepDestroyed(const AParams& params, AParams& result)
{
    int uid = result.GetParam(params.GetParam(0).GetInt32()).GetInt32();
    AUnit* unit = AUnitManager::GetUnitManager()->UnitRetrieveByUID_TempPtr(uid);
    bool destroyed = true;
    if (unit && unit->IsA(AUnitBuilding::m_sClass))
    {
        AVisSafariComponent* safari = static_cast<AVisSafariComponent*>(static_cast<AVisibleUnit*>(unit)->GetComponent(AVisSafariComponent::m_sClass));
        if (safari->GetState() != AVisSafariComponent::SAFARISTATE_DESTROYED)
        {
            destroyed = false;
        }
    }
    return AParam(destroyed);
}

AParam AMission::DinoLureEmitGasNow(const AParams&, AParams&)
{
    Toshi::TCString name("lurebld");
    Toshi::TPCString type = Toshi::TSystem::GetCStringPool()->Get(name);
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!it->IsDying() && it->GetTypeInfo()->GetTypeName() == type)
        {
            ADinoLureComponent* lure = static_cast<ADinoLureComponent*>(static_cast<AVisibleUnit*>(it.Get())->GetComponent(ADinoLureComponent::m_sClass));
            lure->Command_EmitGasNow();
        }
    }
    return AParam(0);
}

AParam AMission::SetAvoidBeaconInstRecharge(const AParams& params, AParams&)
{
    Toshi::TCString name("abeacbld");
    Toshi::TPCString type = Toshi::TSystem::GetCStringPool()->Get(name);
    bool instant = params.GetParam(0).GetBool();
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!it->IsDying() && it->GetTypeInfo()->GetTypeName() == type)
        {
            AAvoidBeaconComponent* beacon = static_cast<AAvoidBeaconComponent*>(static_cast<AVisibleUnit*>(it.Get())->GetComponent(AAvoidBeaconComponent::m_sClass));
            beacon->SetInstantRecharge(instant);
        }
    }
    return AParam(0);
}

AParam AMission::SetUnitUserControlEnable(const AParams& params, AParams& result)
{
    int uid = result.GetParam(params.GetParam(0).GetInt32()).GetInt32();
    AUnit* unit = AUnitManager::GetUnitManager()->UnitRetrieveByUID_TempPtr(uid);
    bool enable = params.GetParam(1).GetBool();
    if (unit && unit->IsA(AUnitStaff::m_sClass))
    {
        static_cast<AUnitStaff*>(unit)->AllowUserControl(enable);
    }
    return AParam(0);
}

AParam AMission::StartMenuFlash(const AParams& params, AParams&)
{
    Toshi::TPCString command = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString());
    AGUIMenu* menu = AGUISystem::GetGUISystem()->GetMenu();
    if (menu)
    {
        // Flash the item and every menu above it; the four toolbar menus continue with their toolbar item
        AGUIMenuItem* item = menu->FindItemByCommand(command, true);
        while (item)
        {
            item->AddState(AGUIMenuItem::STATE_FLASHING);
            if (item == m_pBuildMenuItem)
            {
                item = m_pBuildToolbarItem;
            }
            else if (item == m_pManagerMenuItem)
            {
                item = m_pManagerToolbarItem;
            }
            else if (item == m_pActionsMenuItem)
            {
                item = m_pActionsToolbarItem;
            }
            else if (item == m_pDinosaursMenuItem)
            {
                item = m_pDinosaursToolbarItem;
            }
            else
            {
                item = static_cast<AGUIMenuItem*>(item->GetParent());
            }
        }
    }
    ARootStateController::GetRootStateController()->GetToolbarHudElement()->GetMenuBar()->UpdateMenu();
    return AParam(true);
}

AParam AMission::StopMenuFlash(const AParams& params, AParams&)
{
    Toshi::TPCString command = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString());
    AGUIMenu* menu = AGUISystem::GetGUISystem()->GetMenu();
    if (menu)
    {
        AGUIMenuItem* item = menu->FindItemByCommand(command, true);
        while (item)
        {
            item->RemoveState(AGUIMenuItem::STATE_FLASHING);
            if (item == m_pBuildMenuItem)
            {
                item = m_pBuildToolbarItem;
            }
            else if (item == m_pManagerMenuItem)
            {
                item = m_pManagerToolbarItem;
            }
            else if (item == m_pActionsMenuItem)
            {
                item = m_pActionsToolbarItem;
            }
            else if (item == m_pDinosaursMenuItem)
            {
                item = m_pDinosaursToolbarItem;
            }
            else
            {
                item = static_cast<AGUIMenuItem*>(item->GetParent());
            }
        }
    }
    ARootStateController::GetRootStateController()->GetToolbarHudElement()->GetMenuBar()->UpdateMenu();
    return AParam(true);
}

AParam AMission::SetBuildingArrowTop(const AParams& params, AParams& result)
{
    int uid = result.GetParam(params.GetParam(0).GetInt32()).GetInt32();
    AUnit* unit = AUnitManager::GetUnitManager()->UnitRetrieveByUID_TempPtr(uid);
    Toshi::TVector3 position;
    unit->GetSteer().GetPosition(position);
    m_pBuildingArrow->SetPosition(position);
    m_pBuildingArrow->SetTerrainHeightOffset(unit->GetTrait(16));
    m_pBuildingArrow->SetVisible(true);
    return AParam(true);
}

AParam AMission::IsUnitDead(const AParams& params, AParams& result)
{
    int uid = result.GetParam(params.GetParam(0).GetInt32()).GetInt32();
    Toshi::TManagedPtr<AUnitProxy> proxy;
    AUnitManager::GetUnitManager()->UnitRetrieveByUID(uid, proxy);
    AUnit* unit = AUnit::GetUnitFromProxy(proxy);
    bool dead = true;
    if (unit && !unit->IsUnitDead())
    {
        dead = false;
    }
    return AParam(dead);
}

// Gives back the UID of the unit of a type that comes after the first 'index' ones
AParam AMission::FindUnitType(const AParams& params, AParams&)
{
    Toshi::TCString name(params.GetParam(0).GetString());
    int index = params.GetParam(1).GetInt32();
    Toshi::TPCString type = Toshi::TSystem::GetCStringPool()->Get(name);
    int uid = 0;
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!it->IsDying() && it->GetTypeInfo()->GetTypeName() == type)
        {
            if (index == 0)
            {
                uid = it->GetUID();
                break;
            }
            index--;
        }
    }
    return AParam(uid);
}

AParam AMission::SetJeepsAvailable(const AParams& params, AParams& result)
{
    int jeeps = result.GetParam(params.GetParam(0).GetInt32()).GetInt32();
    AParams miniGameParams(2);
    miniGameParams.SetParam(0, AParam(Toshi::TCString("JeepsMax")));
    miniGameParams.SetParam(1, AParam(jeeps));
    AParams miniGameResult(0);
    AParkManager::GetMiniGameController()->SetParam(m_iCurrentMiniGameParamList, miniGameParams, miniGameResult);
    return AParam(true);
}

AParam AMission::SetJeepsRemaining(const AParams& params, AParams& result)
{
    int jeeps = result.GetParam(params.GetParam(0).GetInt32()).GetInt32();
    AParams miniGameParams(2);
    miniGameParams.SetParam(0, AParam(Toshi::TCString("JeepsRemaining")));
    miniGameParams.SetParam(1, AParam(jeeps));
    AParams miniGameResult(0);
    AParkManager::GetMiniGameController()->SetParam(m_iCurrentMiniGameParamList, miniGameParams, miniGameResult);
    return AParam(true);
}

// The voice-overs of missions 10 to 19. Their sound numbers have no names yet.
void AMission::PlayVictoryVO()
{
    AMissionController* controller = AMissionController::GetInstance();
    ASoundManager* soundManager = ASoundManager::GetInstance();
    switch (controller->GetMissionIndex())
    {
    case 0:
        break;
    case 10:
        soundManager->PlaySound(378);
        break;
    case 11:
        soundManager->PlaySound(703);
        break;
    case 12:
        soundManager->PlaySound(282);
        break;
    case 13:
        soundManager->PlaySound(288);
        break;
    case 14:
        soundManager->PlaySound(375);
        break;
    case 15:
        soundManager->PlaySound(381);
        break;
    case 16:
        soundManager->PlaySound(600);
        break;
    case 17:
        soundManager->PlaySound(706);
        break;
    case 18:
        soundManager->PlaySound(285);
        break;
    case 19:
        soundManager->PlaySound(372);
        break;
    }
}

void AMission::PlayIntroVO()
{
    AMissionController* controller = AMissionController::GetInstance();
    ASoundManager* soundManager = ASoundManager::GetInstance();
    switch (controller->GetMissionIndex())
    {
    case 0:
        break;
    case 10:
        soundManager->PlaySound(376);
        break;
    case 11:
        soundManager->PlaySound(701);
        break;
    case 12:
        soundManager->PlaySound(280);
        break;
    case 13:
        soundManager->PlaySound(286);
        break;
    case 14:
        soundManager->PlaySound(373);
        break;
    case 15:
        soundManager->PlaySound(379);
        break;
    case 16:
        soundManager->PlaySound(598);
        break;
    case 17:
        soundManager->PlaySound(704);
        break;
    case 18:
        soundManager->PlaySound(283);
        break;
    case 19:
        soundManager->PlaySound(370);
        break;
    }
}

void AMission::PlayFailureVO()
{
    AMissionController* controller = AMissionController::GetInstance();
    ASoundManager* soundManager = ASoundManager::GetInstance();
    switch (controller->GetMissionIndex())
    {
    case 0:
        break;
    case 10:
        soundManager->PlaySound(377);
        break;
    case 11:
        soundManager->PlaySound(702);
        break;
    case 12:
        soundManager->PlaySound(281);
        break;
    case 13:
        soundManager->PlaySound(287);
        break;
    case 14:
        soundManager->PlaySound(374);
        break;
    case 15:
        soundManager->PlaySound(380);
        break;
    case 16:
        soundManager->PlaySound(599);
        break;
    case 17:
        soundManager->PlaySound(705);
        break;
    case 18:
        soundManager->PlaySound(284);
        break;
    case 19:
        soundManager->PlaySound(371);
        break;
    }
}

AMission::AMission(bool resumed)
    : m_pFSM(0),
      m_pState(0),
      m_uiFlags(0),
      m_bResumed(resumed),
      m_iEndReason(-1),
      m_iCurrentMiniGameParamList(-1),
      m_bHasRadarDestTarget(false),
      m_pBuildingArrow(0),
      m_aHints(10),
      m_itCurrentHint(&m_aHints, 0),
      m_uiHintFlags(0),
      m_bHintShown(false),
      m_unkA5(true),
      m_unkA6(true),
      m_oDriveNames(10)
{
}

AMission::~AMission()
{
    AGUISystem::GetGUISystem()->RemoveHudElement(&m_oMissionTimer);
    if (m_pBuildingArrow)
    {
        delete m_pBuildingArrow;
        m_pBuildingArrow = 0;
    }
}

bool AMission::Serialise(ASaveData& data)
{
    data.PutValue("MissionState", m_pState->m_pSaveState->m_sName);
    data.PutValue("MissionFlags", m_uiFlags);
    data.PutValue("Resumed", m_bResumed);
    int numTimers = 6;
    data.PutValue("NumTimers", numTimers);
    data.PutValue("TimerArray", m_afTimers, 6);
    data.PutValue("MissionTimer", m_fMissionTimer);
    data.PutValue("EndReason", m_iEndReason);
    data.PutValue("CurrentMiniGameParamList", m_iCurrentMiniGameParamList);
    AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, m_pRadarTarget);
    data.PutValue("HasRadarDestTarget", m_bHasRadarDestTarget);
    AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, m_pMiniGameUnit);
    m_oVars.Serialise(data);
    data.PutValue("EnabledHints", m_uiHintFlags);
    data.PutValue("HintVisible", m_bHintShown);
    return true;
}
