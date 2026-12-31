// AMission::Create: starts the state machine and looks up what the mission's functions need.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AMission.h"
#include "AApplication.h"
#include "AGUIMenuItem.h"
#include "AGUISystem.h"
#include "AMission.h"
#include "AMissionFSM.h"
#include "AParkManager.h"
#include "APositionArrow.h"
#include "ARootTask.h"
#include "TGUIScreen.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

bool AMission::Create(AMissionFSM* fsm)
{
    m_pFSM = fsm;
    m_oVars.SetNumParams(fsm->m_iNumVars);
    m_pFSM->m_oSetupState.Update(this);
    m_pState = m_pFSM->m_oStates.Begin();

    // The time that is left stands in the middle of the top of the screen
    m_oMissionTimer.Init();
    AGUISystem::GetGUISystem()->AddHudElement(&m_oMissionTimer);
    int screenWidth = g_oTheApp.GetRootTask()->GetGUISystem()->GetScreen()->GetWidth();
    int screenHeight = g_oTheApp.GetRootTask()->GetGUISystem()->GetScreen()->GetHeight();
    m_oMissionTimer.SetPosition(screenWidth / 2 - m_oMissionTimer.GetWidth() / 2, AGUISystem::SCREEN_MARGIN_TOP + 30);
    m_oMissionTimer.f5b6a50(2);
    m_oMissionTimer.SetVisible(false);
    m_oMissionTimer.vf16(false);
    m_oControllerListener.Connect(&AParkManager::GetMiniGameController()->GetEventEmitter(), this, OnMiniGameControllerEvent, 0);
    m_pBuildingArrow = new APositionArrow;

    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString drinking = pool->Get("Drinking");
    Toshi::TPCString eating = pool->Get("Eating");
    Toshi::TPCString violent = pool->Get("Violent");
    Toshi::TPCString playing = pool->Get("Playing");
    Toshi::TPCString hunting = pool->Get("Hunting");
    Toshi::TPCString sleeping = pool->Get("Sleeping");
    Toshi::TPCString idle = pool->Get("Idle");
    m_oDriveNames.Insert(drinking, 1);
    m_oDriveNames.Insert(eating, 2);
    m_oDriveNames.Insert(violent, 3);
    m_oDriveNames.Insert(playing, 4);
    m_oDriveNames.Insert(hunting, 5);
    m_oDriveNames.Insert(sleeping, 6);
    m_oDriveNames.Insert(idle, 0);

    AGUIMenu* menu = AGUISystem::GetGUISystem()->GetMenu();
    m_pBuildMenuItem = menu->FindItemByCommand(pool->Get("ParkManager_Build"), true);
    m_pManagerMenuItem = menu->FindItemByCommand(pool->Get("ParkManager_Manager"), true);
    m_pDinosaursMenuItem = menu->FindItemByCommand(pool->Get("ParkManager_Dinosaurs"), true);
    m_pActionsMenuItem = menu->FindItemByCommand(pool->Get("ParkManager_Actions"), true);
    m_pBuildToolbarItem = menu->FindItemByCommand(pool->Get("Build"), true);
    m_pManagerToolbarItem = menu->FindItemByCommand(pool->Get("Manager"), true);
    m_pDinosaursToolbarItem = menu->FindItemByCommand(pool->Get("Dinosaurs"), true);
    m_pActionsToolbarItem = menu->FindItemByCommand(pool->Get("Actions"), true);
    return true;
}
