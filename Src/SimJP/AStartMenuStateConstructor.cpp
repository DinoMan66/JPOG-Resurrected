// AStartMenuState: constructor and destructor, apart from the class factories in AStartMenuState.cpp, and pausing the park.
#include "AWeatherManager.h"
#include "AStartMenuState.h"
#include "AApplication.h"
#include "AGUIMenuItem.h"
#include "AGUISystem.h"
#include "AMissionController.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "ASoundManager.h"
#include "PGUIDialog.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "TTerrainShader.h"

extern AApplication g_oTheApp;

Toshi::TGUIWidget* AStartMenuState::ms_pBackgroundMask = 0;

AStartMenuState::AStartMenuState() : AMenuState(static_cast<AGUISystem::Menu>(1))
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    Toshi::TCStringPool* stringPool = Toshi::TSystem::GetCStringPool();
    m_pSaveGameItem = m_pMenuItem->FindChildItem(stringPool->Get("SaveGame"), true);
    m_pLoadGameItem = m_pMenuItem->FindChildItem(stringPool->Get("LoadGame"), true);
    m_pLeaveParkItem = m_pMenuItem->FindChildItem(stringPool->Get("LeavePark"), true);
    m_pOptionsItem = m_pMenuItem->FindChildItem(stringPool->Get("Options"), true);
    if (ms_pBackgroundMask == 0)
    {
        ms_pBackgroundMask = guiSystem->GetSkuDialog("BackgroundMask");
    }
    GenerateDebugMenu();
}

AStartMenuState::~AStartMenuState()
{
}

bool AStartMenuState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (command == 4 || command == 5 || command == 6 || command == 7)
    {
        RemoveSelf();
        return true;
    }
    return AMenuState::ProcessCommand(command, widget);
}

void AStartMenuState::OnInsertion()
{
    AParkManager::GetParkManager()->Pause(true);
    AParkManager::GetWeatherManager()->SetAestheticsPaused(true);
    AParkManager::GetTerrain()->GetTerrainShader()->vf50(true);
    ASoundManager::Pause(true);
    AMenuState::OnInsertion();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() & ~0x40));
}

void AStartMenuState::OnRemoval()
{
    ASoundManager::UnPause(true);
    AParkManager::GetParkManager()->Pause(false);
    AParkManager::GetWeatherManager()->SetAestheticsPaused(false);
    AParkManager::GetTerrain()->GetTerrainShader()->vf50(false);
    AMenuState::OnRemoval();
}

bool AStartMenuState::OnLeaveParkResponse(AStartMenuState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        ASoundManager::GetInstance()->StopAllSounds();
        AMissionController* missionController = g_oTheApp.GetRootTask()->GetMissionController();
        if (missionController != 0 && missionController->IsMissionRunning())
        {
            missionController->EndCurrentMission();
        }
        state->ReturnToFrontEnd();
    }
    else
    {
        state->RemoveSelf();
    }
    return false;
}
