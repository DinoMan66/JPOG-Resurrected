// AGUISystem::SetupGUIMenus: the menu styles and menus, the pointer, and the HUD dialogs that are always on the screen.
// The original has local out-of-line copies of the string assignment and destructors in this file
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AGUISystem.h"
#include "AStartMenuState.h"
#include "AUnit.h"
#include "PGUIDialog.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TSystem.h"

void AGUISystem::SetupGUIMenus()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    m_pListMenuStyle = m_pMenu->CreateMenuStyleGroup("CurrentItem", "CurrentItemSelected", "NextItem", 0, "CurrentMenu", "NextMenuTemplate");
    m_pDiscMenuStyle = m_pMenu->CreateMenuStyleGroup("CurrentDiscItem", "CurrentDiscItemSelected", "NextItem", 0, "CurrentDiscMenu", 0);
    m_pDiscMenuStyleNoIcon = m_pMenu->CreateMenuStyleGroup("CurrentDiscItemNoIcon", "CurrentDiscItemNoIconSelected", "NextItem", 0, "CurrentDiscMenu", 0);
    m_pMenu->Load("Data/GUI/StrtMenu.ini", m_pDiscMenuStyle, m_pDiscMenuStyleNoIcon);
    m_pMenu->Load("Data/GUI/MngrMenu.ini", m_pDiscMenuStyle, m_pDiscMenuStyleNoIcon);
    m_pMenu->Load("Data/GUI/BldMenu.ini", m_pDiscMenuStyle, m_pDiscMenuStyleNoIcon);
    m_pInputContext->Create();
    m_pScreen->SetPointerImage(m_pInterface->FindTextureSection(pool->Get("cursor_default")), 0, 0);
    m_pScreen->SetPointerSpeed(1.0f);
    m_pScreen->SetPointerVisible(false);

    // The bottom left panel
    m_pHUDDialog = GetSkuDialog("BackHUD");
    m_pScreen->AddWidget(m_pHUDDialog, false);
    m_pHUDDialog->Layout(-1, -1);
    m_pHUDDialog->Pack();
    m_pHUDDialog->SetPosition(SCREEN_MARGIN_LEFT + 12, m_pScreen->GetHeight() - m_pHUDDialog->GetHeight() - 12 - SCREEN_MARGIN_BOTTOM);
    m_pHUDDialog->SetState(4u, 0u);
    m_pHUDDialog->SetState(1u, 1u);

    // The context buttons and their icons
    m_pContextMenu = GetSkuDialog("ContextButtonHUD");
    m_pScreen->AddWidget(m_pContextMenu, false);
    m_pContextMenu->Layout(-1, -1);
    m_pContextMenu->Pack();
    m_pContextMenu->SetPosition(SCREEN_MARGIN_LEFT, m_pScreen->GetHeight() - SCREEN_MARGIN_BOTTOM - m_pContextMenu->GetHeight());
    m_pContextMenu->SetState(4u, 0u);
    m_pContextMenu->SetState(1u, 1u);
    m_apContextButtons[0] = m_pContextMenu->FindNamedChild(pool->Get("CONTEXT1"));
    m_apContextButtons[1] = m_pContextMenu->FindNamedChild(pool->Get("CONTEXT2"));
    m_apContextButtons[2] = m_pContextMenu->FindNamedChild(pool->Get("CONTEXT3"));
    m_apContextButtons[3] = m_pContextMenu->FindNamedChild(pool->Get("CONTEXT4"));
    m_apContextIcons[0] = m_pContextMenu->FindNamedChild(pool->Get("CONTEXTICON1"));
    m_apContextIcons[1] = m_pContextMenu->FindNamedChild(pool->Get("CONTEXTICON2"));
    m_apContextIcons[2] = m_pContextMenu->FindNamedChild(pool->Get("CONTEXTICON3"));
    m_apContextIcons[3] = m_pContextMenu->FindNamedChild(pool->Get("CONTEXTICON4"));
    m_pInputContext->SetContextButton(0, 0x10009, m_apContextButtons[0], 0);
    m_pInputContext->SetContextButton(1, 0x1000A, m_apContextButtons[1], 0);
    m_pInputContext->SetContextButton(2, 0x1000B, m_apContextButtons[2], 0);
    m_pInputContext->SetContextButton(3, 0x1000C, m_apContextButtons[3], 0);

    // The error message, hidden until there is one
    m_pRadarDialog = GetSkuDialog("ErrorMessageHUD");
    m_pScreen->AddWidget(m_pRadarDialog, false);
    m_pRadarDialog->Layout(-1, -1);
    m_pRadarDialog->Pack();
    m_pRadarDialog->SetState(4u, 0u);
    m_pRadarDialog->SetState(1u, 0u);
    m_pFeatureMessage = m_pRadarDialog->FindNamedChild(pool->Get("Message"));

    // The loading status, at the bottom middle
    m_pStatusPanel = GetSkuDialog("LoadStatusDialog");
    m_pScreen->AddWidget(m_pStatusPanel, false);
    m_pStatusPanel->Layout(-1, -1);
    m_pStatusPanel->Pack();
    m_pStatusPanel->SetState(4u, 0u);
    m_pStatusPanel->SetState(1u, 0u);
    m_pStatusPanel->SetPosition((m_pScreen->GetWidth() - m_pStatusPanel->GetWidth()) / 2, m_pScreen->GetHeight() - m_pStatusPanel->GetHeight() - 0x28 - SCREEN_MARGIN_BOTTOM);
    m_pStatusLabel = m_pStatusPanel->FindNamedChild(pool->Get("Message"));

    m_pMenu->SetScreenMarginLeft(DIALOG_MARGIN_LEFT);
    m_pMenu->SetScreenMarginRight(DIALOG_MARGIN_RIGHT);
    m_pMenu->SetScreenMarginTop(DIALOG_MARGIN_TOP + 0x30);
    m_pMenu->SetScreenMarginBottom(m_pScreen->GetHeight() - m_pHUDDialog->GetYPos() + 8);
    AUnit::InitialiseAllToshiStatics();
    AStartMenuState::GenerateDebugMenu();
}
