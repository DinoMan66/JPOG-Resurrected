// AFrontEndScenarioState: the panel next to the mission list follows the selected mission.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AFrontEndScenarioState.h"
#include "AApplication.h"
#include "AMissionController.h"
#include "ARootTask.h"
#include "PGUIItemData.h"
#include "PGUIListBox.h"
#include "PPropertyValue.h"
#include "TGUIWidget.h"
#include "TSystem.h"
#include "AGUICommands.h"
#include "AGUISystem.h"
#include "PGUIButton.h"
#include "PGUIDialog.h"
#include "TGUIScreen.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

bool AFrontEndScenarioState::OnRowChange(AFrontEndScenarioState* state, PGUIListBox* list, Toshi::PGUIItemChangeEvent* event)
{
    AMissionController* missionController = g_oTheApp.GetRootTask()->GetMissionController();
    int mission = missionController->FindMissionForName(state->m_pMissionList->GetSelectedItem()->GetParameterValues()[0].GetTLString());
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (mission >= 0 && mission < missionController->GetNumMissions())
    {
        if (missionController->IsMissionComplete(mission))
        {
            state->m_pCompleteIcon->SetState(4u, 4u);
            state->m_pCompleteIcon->SetState(0x10u, 0x10u);
        }
        else
        {
            state->m_pCompleteIcon->SetState(4u, 0u);
            state->m_pCompleteIcon->SetState(0x10u, 0u);
        }
        if (!g_84b480)
        {
            if (missionController->IsMissionTutorial(mission))
            {
                state->m_pMissionType->SetParameter(0, locale->Get("Mission_Tutorial"));
            }
            else
            {
                state->m_pMissionType->SetParameter(0, locale->Get("Mission_Advanced"));
            }
        }
        else if (missionController->IsMissionAttack(mission))
        {
            state->m_pMissionType->SetParameter(0, locale->Get("Mission_Attack"));
        }
        else if (missionController->IsMissionMuster(mission))
        {
            state->m_pMissionType->SetParameter(0, locale->Get("Mission_Muster"));
        }
        else if (missionController->IsMissionSafari(mission))
        {
            state->m_pMissionType->SetParameter(0, locale->Get("Mission_Safari"));
        }
        else if (missionController->IsMissionRescue(mission))
        {
            state->m_pMissionType->SetParameter(0, locale->Get("Mission_Rescue"));
        }
        if (state->m_pDescription)
        {
            if (missionController->IsMissionOpen(mission) == true)
            {
                state->m_pDescription->SetParameter(0, missionController->GetMissionDescription(mission));
            }
            else if (g_84b480 == true)
            {
                state->m_pDescription->SetParameter(0, locale->Get("Mission_Disabled"));
            }
            else
            {
                state->m_pDescription->SetParameter(0, locale->Get("Mission_Exercise_Disabled"));
            }
            state->UpdatePreview(mission);
        }
    }
    return true;
}

// Fills the list with the missions, or with the exercises, and selects the first one that is not complete yet
void AFrontEndScenarioState::OnInsertion()
{
    AFrontEndDialogState::OnInsertion();
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    m_pDialog->SetPosition(0, 0);
    m_pDialog->SetFixedSize(guiSystem->GetScreen()->GetWidth(), guiSystem->GetScreen()->GetHeight());
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
        static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    m_oHUDState.ClearBackgroundPicture();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pMissionList = static_cast<PGUIListBox*>(m_pDialog->FindNamedChild("ScenarioList"));
    m_pMissionList->RemoveAllItems();
    m_pMissionList->RefreshItemList();
    AMissionController* missionController = g_oTheApp.GetRootTask()->GetMissionController();
    PGUIItemData* firstOpenItem = 0;
    PGUIItemData* lastItem = 0;
    int mission = 1;
    int numMissions = missionController->GetNumMissions();
    for (int i = 1; i < numMissions; i++)
    {
        if (g_84b480 == true)
        {
            if (!missionController->IsMissionAction(i))
            {
                continue;
            }
            if (m_unk88 < 0)
            {
                m_unk88 = i;
                mission = i;
            }
        }
        else if (missionController->IsMissionAction(i) == true)
        {
            // The exercises stand in front of the missions
            break;
        }
        if (missionController->IsMissionEnabled(i))
        {
            unsigned int state = 4;
            if (missionController->IsMissionOpen(i) == true)
            {
                state = 5;
            }
            PGUIItemData* item = new PGUIItemData(1, state);
            item->GetParameterValues()[0] = missionController->GetMissionName(i);
            m_pMissionList->AddItem(item);
            if (!lastItem && mission == m_unk88)
            {
                lastItem = item;
                mission = i;
            }
            if (!firstOpenItem && !missionController->IsMissionComplete(i))
            {
                firstOpenItem = item;
                mission = i;
            }
        }
    }
    m_pMissionList->RefreshItemList();
    if (firstOpenItem)
    {
        m_pMissionList->SelectItem(firstOpenItem);
        m_pMissionList->RefreshItemList();
    }
    else if (lastItem)
    {
        m_pMissionList->SelectItem(lastItem);
        m_pMissionList->RefreshItemList();
    }
    m_pCompleteIcon = m_pDialog->FindNamedChild("Completed");
    if (missionController->IsMissionComplete(mission))
    {
        m_pCompleteIcon->SetState(4u, 4u);
        m_pCompleteIcon->SetState(0x10u, 0x10u);
    }
    else
    {
        m_pCompleteIcon->SetState(4u, 0u);
        m_pCompleteIcon->SetState(0x10u, 0u);
    }
    UpdatePreview(mission);
    m_pDescription = m_pDialog->FindNamedChild("ScenarioInfo");
    m_pMissionType = m_pDialog->FindNamedChild("Tutorial");
    if (m_pDescription)
    {
        if (g_84b480 == true)
        {
            if (missionController->IsMissionAttack(mission))
            {
                m_pMissionType->SetParameter(0, locale->Get("Mission_Attack"));
            }
            else if (missionController->IsMissionMuster(mission))
            {
                m_pMissionType->SetParameter(0, locale->Get("Mission_Muster"));
            }
            else if (missionController->IsMissionSafari(mission))
            {
                m_pMissionType->SetParameter(0, locale->Get("Mission_Safari"));
            }
            // The original asks for a safari mission here too, so this is never reached (OnRowChange has it right)
            else if (missionController->IsMissionSafari(mission))
            {
                m_pMissionType->SetParameter(0, locale->Get("Mission_Rescue"));
            }
            if (missionController->IsMissionOpen(mission) == true)
            {
                m_pDescription->SetParameter(0, missionController->GetMissionDescription(mission));
            }
            else
            {
                m_pDescription->SetParameter(0, locale->Get("Mission_Disabled"));
            }
        }
        else
        {
            if (missionController->IsMissionTutorial(mission))
            {
                m_pMissionType->SetParameter(0, locale->Get("Mission_Tutorial"));
            }
            else
            {
                m_pMissionType->SetParameter(0, locale->Get("Mission_Advanced"));
            }
            if (missionController->IsMissionOpen(mission) == true)
            {
                m_pDescription->SetParameter(0, missionController->GetMissionDescription(mission));
            }
            else
            {
                m_pDescription->SetParameter(0, locale->Get("Mission_Exercise_Disabled"));
            }
        }
    }
    AGUIInputContext::AddWidgetAction(m_pMissionList, 0x1000B, static_cast<AGUICommands::eSimJPCommandEnum>(7));
    m_oMissionChangeListener.Connect(m_pMissionList->GetItemChangeEmitter(), this, OnRowChange, 0);
    ConnectButton(m_oStartListener, m_pDialog, "Start", this, OnStartEvent);
    Toshi::TGUIWidget* heading = m_pDialog->FindNamedChild("Heading");
    if (heading)
    {
        if (!g_84b480)
        {
            heading->SetParameter(0, Toshi::TSystem::GetLocale()->Get("Mission_Exercise"));
        }
        else
        {
            heading->SetParameter(0, Toshi::TSystem::GetLocale()->Get("Mission_SelectMission"));
        }
    }
}
