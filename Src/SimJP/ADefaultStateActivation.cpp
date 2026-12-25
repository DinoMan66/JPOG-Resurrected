// ADefaultState: construction and switching the state on and off.
#include "ADefaultState.h"
#include "AApplication.h"
#include "ACheatActivator.h"
#include "AGameController.h"
#include "AGUISystem.h"
#include "AMoviePlayer.h"
#include "AMusicManager.h"
#include "AParkEventSystem.h"
#include "ARootTask.h"
#include "AUnit.h"
#include "AParkManager.h"
#include "AUnitSelection.h"
#include "ACameraManager.h"
#include "ACamera.h"

extern AApplication g_oTheApp;

ADefaultState::ADefaultState()
    : m_unk60(0.1f), m_unk64(0.0f), m_bHUDVisible(true), m_bShowHUDAfterwards(true)
{
    Toshi::AMoviePlayer* player = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (player)
    {
        player->StopMovie();
        player->ShutdownMoviePlayer();
    }
}

ADefaultState::~ADefaultState()
{
}

bool ADefaultState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    if (IsExactly(m_sClass) && g_oTheApp.GetRootTask()->GetGameController()->GetCheatActivator()->ProcessCheatCodeInput(event, inputMap) == true)
    {
        return true;
    }
    return AScrollingState::ProcessInput(event, inputMap);
}

void ADefaultState::OnInsertion()
{
    AGameState::OnInsertion();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x59F4B));
    m_pFollowCameraClass = Toshi::TClass::Find("AFollowCamera", 0);
    m_pWorldCameraClass = Toshi::TClass::Find("AWorldCamera", 0);
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0xC));
    AMusicManager::GetInstance()->StartAmbientLoop();
}

void ADefaultState::OnDeactivate()
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    m_oFolderListener.Disconnect();
    m_oEventListener.Disconnect();
    m_bHUDVisible = guiSystem->IsHUDVisible();
    guiSystem->SetHUDVisible(m_bShowHUDAfterwards);
    AScrollingState::OnDeactivate();
}

void ADefaultState::FlushUnitProxy()
{
    m_oPreviousUnit = 0;
    m_oSelectedUnit = 0;
}

void ADefaultState::OnRemoval()
{
    m_oPreviousUnit = 0;
    m_oSelectedUnit = 0;
    AGameState::OnRemoval();
}

void ADefaultState::OnActivate()
{
    AScrollingState::OnActivate();
    g_oTheApp.GetRootTask()->GetGameController()->GetCheatActivator()->ResetCheatCodeInput();
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    m_unk64 = 0.0f;
    m_oFolderListener.Connect(&AParkEventSystem::GetParkEventSystem()->m_oEventAddedEmitter, this, OnParkEvent, 0);
    m_oEventListener.Connect(&AParkEventSystem::GetParkEventSystem()->m_oEventRemovedEmitter, this, OnParkEvent, 0);
    if (!AGameController::IsInitialisePark())
    {
        guiSystem->SetHUDVisible(false);
    }
    else
    {
        guiSystem->SetHUDVisible(m_bHUDVisible);
    }
    if (sm_bChangeCameraOnActivate)
    {
        AParkManager::GetUnitSelection()->GetSelectedUnit(m_oSelectedUnit);
        UpdateSelectedUnit();
        if (m_oSelectedUnit.IsValid())
        {
            ACameraManager::GetCameraManager()->SetCameraType(m_pFollowCameraClass);
        }
        else
        {
            ACameraManager::GetCameraManager()->SetCameraType(m_pWorldCameraClass);
        }
        ACameraManager::GetCameraManager()->GetActiveCamera()->SetProjectionCentre(0.5f, 0.5f, true);
    }
    AParkManager::GetUnitSelection()->SetSelectionType(static_cast<AUnitSelection::UnitSelectionType>(0));
    AParkManager::GetUnitSelection()->SetSelectionColour(static_cast<AUnitSelection::UnitSelectionColour>(1));
    AParkManager* parkManager = AParkManager::GetParkManager();
    if (parkManager->m_bNewGame)
    {
        parkManager->m_bNewGame = false;
    }
}
