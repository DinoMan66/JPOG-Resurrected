// AToolbarHudElement::Init: the widgets, the commands and the listeners of the menu bar.
// This file calls the assignment and the destructor of the pooled strings out of line
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AToolbarHudElement.h"
#include "AGUIMenuItem.h"
#include "AGUISystem.h"
#include "AUnit.h"
#include "PGUIButton.h"
#include "PGUIMenuBar.h"
#include "PGUIMenuTree.h"
#include "TGUIActionEvent.h"
#include "TGUIRolloverEvent.h"
#include "TGUIScreen.h"
#include "TGUIWidget.h"
#include "TLString.h"
#include "TSystem.h"

bool AToolbarHudElement::Init()
{
    bool result = AHudElement::Init();
    f5ae680(AGUISystem::GetGUISystem()->GetHUDDialog(static_cast<AGUIGameHUD::HUDComponents>(8)), false);
    vf16(true);
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    m_pBackButton = f5ae7f0()->FindNamedChild("Back");
    m_pMenuBar = static_cast<PGUIMenuBar*>(f5ae7f0()->FindNamedChild("MenuPanel"));
    m_pHint = f5ae7f0()->FindNamedChild("MenuTooltip");
    m_oBackListener.Connect(&static_cast<PGUIButton*>(f5ae7f0()->FindNamedChild(pool->Get("Back")))->m_oActionEmitter, this, OnBackEvent, 0);
    m_oOrdersCommand = pool->Get("ParkManager_Toolbar");
    m_oMenu0 = pool->Get("ParkManager_Build");
    m_oMenu1 = pool->Get("ParkManager_Manager");
    m_oMenu2 = pool->Get("ParkManager_Dinosaurs");
    m_oMenu3 = pool->Get("ParkManager_Actions");
    m_oMenuCommand0 = pool->Get("Build");
    m_oMenuCommand1 = pool->Get("Manager");
    m_oMenuCommand2 = pool->Get("Dinosaurs");
    m_oMenuCommand3 = pool->Get("Actions");
    m_oStartMenuCommand = pool->Get("StartMenu");
    m_pMenu = AGUISystem::GetGUISystem()->GetMenu();
    m_pMenuBar->DeleteAllWidgets();
    m_pMenuBar->SetMenuTree(m_pMenu);
    m_pHint->SetParameter(0, Toshi::TLString());
    SetSelectedUnit(0);
    SetVisible(true);
    m_oActionListener.Connect(m_pMenu->GetActionEmitter(), this, OnActionEvent, 0);
    m_oRolloverListener.Connect(AGUISystem::GetGUISystem()->GetScreen()->GetRolloverEmitter(), this, OnRolloverEvent, 0);
    return result;
}
