// AMission: one mission and the script functions it offers.
#include "AParams.h"
#include "AMission.h"
#include "APhotoAlbum.h"
#include "AMissionController.h"
#include "AVisBalloonComponent.h"
#include "APhotoAlbum.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "ATriggerManager.h"
#include "ATrigger.h"
#include "AParkInfo.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AMission)

bool AMission::IsSerialiseable()
{
    return true;
}

bool AMission::HasResumed()
{
    return m_bResumed;
}

AParams& AMission::GetVars()
{
    return *reinterpret_cast<AParams*>(m_aVars);
}

AParam AMission::GetDinoCount(const AParams& params, AParams& result)
{
    int count = g_850064->m_iNumDinoTypes;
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
    int available = g_850044->m_iMaxPhotoCount - g_850044->f5bf880();
    return AParam(available);
}

AParam AMission::GetPhotosUsed(const AParams& params, AParams& result)
{
    int used = g_850044->f5bf880();
    return AParam(used);
}

AParam AMission::GetTotalPhotoScore(const AParams& params, AParams& result)
{
    int score = g_850044->GetAccumulatedPhotoScores();
    return AParam(score);
}

AParam AMission::ResetPhotoAlbum(const AParams& params, AParams& result)
{
    g_850044->f5bd990(true);
    bool success = true;
    return AParam(success);
}

AParam AMission::SetMissionWon(const AParams& params, AParams& result)
{
    g_852e44->f6a3e90(-1, 1);
    bool success = true;
    return AParam(success);
}

AParam AMission::RemoveGenericDestRadarTarget(const AParams& params, AParams& result)
{
    m_unk7C = false;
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
    int count = g_850048->m_iVisitorPopulation;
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
    if (m_iNumCompleted == m_pDefinition->m_iNumObjectives)
    {
        return true;
    }
    return false;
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
    if (params.NumParams() == 0 || params.GetParam(0).GetBool() == true)
    {
        g_850030->SetParkState(static_cast<AParkManager::ParkState>(2));
    }
    else
    {
        g_850030->SetParkState(static_cast<AParkManager::ParkState>(3));
    }
    return AParam(true);
}

AParam AMission::SetParkOpen(const AParams& params, AParams&)
{
    return AParam(g_850030->SetParkState(static_cast<AParkManager::ParkState>(params.GetParam(0).GetBool() ? 2 : 1)));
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
    g_8500a0->SetWeather(static_cast<AWeatherManager::WEATHERTYPE>(params.GetParam(0).GetInt32()));
    return AParam(true);
}

AParam AMission::SetCPHIL(const AParams& params, AParams&)
{
    g_850050->ForceSetCphil(params.GetParam(0).GetFloat());
    return AParam(true);
}

AParam AMission::SetDefaultMiniGameParamList(const AParams& params, AParams&)
{
    g_85003c->SetDefaultParamList(params.GetParam(0).GetInt32());
    return AParam(true);
}

AParam AMission::SetMaximumPhotos(const AParams& params, AParams&)
{
    g_850044->m_iMaxPhotoCount = params.GetParam(0).GetInt32();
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
    int count = 0;
    for (int i = 0; i < g_852e44->GetObjectiveCount(); i++)
    {
        if (g_852e44->IsObjectiveComplete(i) == true)
        {
            count++;
        }
    }
    return AParam(count);
}

AParam AMission::GetObjectiveStatus(const AParams& params, AParams&)
{
    return AParam(g_852e44->IsObjectiveComplete(params.GetParam(0).GetInt32() - 1));
}

AParam AMission::LockCurrentWeather(const AParams& params, AParams&)
{
    g_8500a0->m_bWeatherLocked = params.GetParam(0).GetBool();
    return AParam(true);
}

AParam AMission::RemoveBuildingArrow(const AParams&, AParams&)
{
    m_pBuildingArrow->f6aafb0(false);
    return AParam(true);
}

AParam AMission::HasMissionTimerElapsed(const AParams&, AParams&)
{
    return AParam(m_fMissionTimer <= g_850054->m_fTotalParkTime ? true : false);
}

AParam AMission::StartMissionTimer(const AParams& params, AParams&)
{
    m_fMissionTimer = g_850054->m_fTotalParkTime + params.GetParam(0).GetFloat();
    return AParam(true);
}

AParam AMission::StartTimer(const AParams& params, AParams&)
{
    m_afTimers[params.GetParam(0).GetInt32() - 1] = params.GetParam(1).GetFloat();
    return AParam(true);
}

AParam AMission::HasTimerElapsed(const AParams& params, AParams&)
{
    return AParam(m_afTimers[params.GetParam(0).GetInt32() - 1] <= 0.0f ? true : false);
}

AParam AMission::SetHintFlag(const AParams& params, AParams&)
{
    m_iHintFlags |= params.GetParam(0).GetInt32();
    return AParam();
}

AParam AMission::SetObjectiveStatus(const AParams& params, AParams&)
{
    g_852e44->SetObjectiveStatus(params.GetParam(0).GetInt32() - 1, params.GetParam(1).GetBool());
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
    if (params.GetParam(0).GetInt32() == 0)
    {
        satisfaction = g_850048->m_fCurrentESAT;
    }
    return AParam(satisfaction);
}

AParam AMission::GetParkMode(const AParams& params, AParams&)
{
    bool isMode = false;
    int mode = params.GetParam(0).GetInt32();
    if (mode == 0)
    {
        if (g_850030->GetParkState() == 2)
        {
            isMode = true;
        }
    }
    else if (mode == 1)
    {
        if (g_850030->GetParkState() == 4)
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
