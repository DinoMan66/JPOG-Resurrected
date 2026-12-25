// AGUISystem: showing the HUD, dialogs and menus.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AGUISystem.h"
#include "AHudElement.h"
#include "AGameDialog.h"
#include "PGUIMenuTree.h"
#include "PGUIMenuDialog.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "PGUIDialog.h"
#include "TGUIScreen.h"
#include "TGUIWidget.h"

extern AApplication g_oTheApp;

void AGUISystem::UpdateHUDComponents()
{
    if (m_pRadarDialog)
    {
        ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
        m_pRadarDialog->SetVisible(m_bHUDVisible && (state.m_oHUDState.GetHUD() & 0x80));
        AGUIGameHUD::HUDComponents components = static_cast<AGUIGameHUD::HUDComponents>(0);
        if (m_bHUDVisible)
        {
            components = state.m_oHUDState.GetHUD();
        }
        for (Toshi::TNodeList<AHudElement>::Iterator it = m_oHudElements.Begin(); it != m_oHudElements.End(); ++it)
        {
            it->SetHudVisibility(components);
        }
    }
}

bool AGUISystem::DeactivateDialog(AGameDialog* dialog)
{
    if (dialog->GetList() != &m_oGameDialogs)
    {
        return true;
    }
    PGUIDialog* widget = dialog->GetGUIDialog();
    m_oGameDialogs.Remove(dialog);
    PopDialog();
    if (widget->GetParentWidget())
    {
        dialog->OnDeactivate();
        RemoveDialog(widget);
        return true;
    }
    return false;
}

void AGUISystem::PushDialog(DialogLocation location)
{
    if (!m_oGameDialogs.IsEmpty())
    {
        if (location != 4 || m_oGameDialogs.Tail()->GetLocation() == 4)
        {
            m_oGameDialogs.Tail()->GetGUIDialog()->SetVisible(false);
        }
    }
}

void AGUISystem::AddDialog(Toshi::TGUIWidget* dialog)
{
    dialog->SetVisible(true);
    Toshi::TGUIWidget* hudDialog = m_pHUDDialog;
    m_pScreen->AddWidgetBefore(dialog, hudDialog);
}

AGUIMenuItem* AGUISystem::DeactivateMenu()
{
    m_pScreen->ReleaseFocus(m_pMenu->GetCurrentMenu());
    m_pMenu->CancelMenu();
    return static_cast<AGUIMenuItem*>(m_pMenu->GetSelectedMenuItem());
}

bool AGUISystem::ActivateMenu(AGUIMenuItem* item, int x, int y)
{
    return m_pMenu->InvokeMenu(item, x, y);
}

void AGUISystem::UnlockHintMessage()
{
    m_bHintLocked = false;
    UpdateHintMessageText(Toshi::TLString());
}
