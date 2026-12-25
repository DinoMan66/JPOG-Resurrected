// AGameController: a new game.
#include "AGameController.h"
#include "AFeatureInfo.h"
#include "ASoundManager.h"
#include "AParkManager.h"
#include "AParkEventSystem.h"
#include "AWallManager.h"
#include "AMissionController.h"
#include "AGUISystem.h"
#include "AParticleSystem.h"
#include "TSystem.h"
#include "PGUIItemData.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AFloraPlacementState.h"

extern AApplication g_oTheApp;

void __stdcall f690430();

// The items of the last game are shown again
static bool __stdcall f472870(PGUIMenuTreeItem* item, void*)
{
    item->RemoveState(0x10);
    return true;
}

void AGameController::ResetForNewGame()
{
    AFeatureInfo* featureInfo = g_oTheApp.GetRootTask()->GetFeatureInfo();
    featureInfo->ClearAll();
    ASoundManager::ResetPause();
    f690430();
    AGameController* controller = g_oTheApp.GetRootTask()->GetGameController();
    if (controller)
    {
        m_uiDisabledSystems = 0;
        AParkManager* parkManager = controller->m_pParkManager;
        if (parkManager)
        {
            AParkManager::GetParkEventSystem()->RemoveAllEvents();
            parkManager->ResetResearchManager();
        }
    }
    AFloraPlacementState::sm_TreesPlaced = false;
    AWallManager::sm_bUpgradeDone = false;
    featureInfo->SetFeatureAllowed(Toshi::TSystem::GetCStringPool()->Get("AHeadOfficeObjectivesDialog"), false);
    AMissionController::GetInstance()->ClearFossilGrounds();
    AMissionController::GetInstance()->EndCurrentMission();
    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    guiSystem->UnlockHintMessage();
    guiSystem->GetMenu()->RecurseTree(0, 0, f472870, 0);
    g_oTheApp.GetRootTask()->GetParticleSystem()->CreateModels();
}
