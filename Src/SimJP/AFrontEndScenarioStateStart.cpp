// AFrontEndScenarioState: starting the selected mission; apart from the event handlers, which call it out of line.
#include "AFrontEndScenarioState.h"
#include "AApplication.h"
#include "ADefaultState.h"
#include "AGameController.h"
#include "AMissionController.h"
#include "AMusicManager.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "PGUIItemData.h"
#include "PGUIListBox.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

AFrontEndScenarioState::AFrontEndScenarioState()
    : AFrontEndDialogState("FrontEndScenario"), m_pMissionList(0), m_pDescription(0), m_unk88(-1)
{
}

AFrontEndScenarioState::~AFrontEndScenarioState()
{
    m_pMissionList->DeleteItemList();
    m_pMissionList->RemoveAllItems();
}

void AFrontEndScenarioState::Start()
{
    AMissionController* missionController = g_oTheApp.GetRootTask()->GetMissionController();
    int mission = missionController->FindMissionForName(m_pMissionList->GetSelectedItem()->GetParameterValues()[0].GetTLString());
    if (mission >= 0 && mission < missionController->GetNumMissions())
    {
        ASoundManager::GetInstance()->StopAllSounds();
        AMusicManager::GetInstance()->StopAllMusic(1000.0f);
        g_oTheApp.GetRootTask()->GetGameController()->ResetForNewGame();
        AGameController::SetInitialisePark(false);
        missionController->SetCurrentMission(mission);
        TransferControl(new ADefaultState);
    }
}
