// AGUIInputContext: the context buttons of the screen and the menu that offers the same commands.
#include "AGUISystem.h"
#include "AGameState.h"
#include "AParkManager.h"
#include "ARootStateController.h"
#include "PGUIItemData.h"
#include "PPropertyValue.h"
#include "TGUIActionEvent.h"
#include "TGUIScreen.h"
#include "TGUIWidget.h"
#include "TGUIWidgetAction.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AGUIInputContext)

AGUIInputContext::AGUIInputContext()
    : m_pMenu(0), m_bMenuOpen(false), m_pMenuWidget(0)
{
}

AGUIInputContext::~AGUIInputContext()
{
    if (m_pMenu)
    {
        delete m_pMenu;
    }
}

void AGUIInputContext::SetContextButton(int item, int command, Toshi::TGUIWidget* widget, int parameter)
{
    m_oContextCommands.InsertTail(new ContextButton(command, widget, parameter, m_pMenu->GetRootItem()->PGUIMenuTreeItem::FindChildItem(0)->PGUIMenuTreeItem::FindChildItem(item)));
}

void AGUIInputContext::RemoveContextButton(Toshi::TGUIWidget* widget)
{
    for (Toshi::TNodeList<ContextCommandInfo>::Iterator it = m_oContextCommands.Begin(); it != m_oContextCommands.End(); ++it)
    {
        if (widget == static_cast<ContextButton*>(it.Get())->m_pWidget)
        {
            delete m_oContextCommands.Remove(it.Get());
            return;
        }
    }
}

void AGUIInputContext::UpdateStatusDisplay()
{
    AGUISystem::GetGUISystem();
    ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    Toshi::TNodeList<ContextCommandInfo>::Iterator it = m_oContextCommands.Begin();
    int button = 0;
    for (; it != m_oContextCommands.End(); ++it)
    {
        if (state.GetHUDState().GetContextCommand(button) == 0)
        {
            SetContextCommand(*it.Get(), 0, Toshi::TLString());
        }
        button++;
    }
    TGUIInputContext::UpdateStatusDisplay();
    it = m_oContextCommands.Begin();
    button = 0;
    for (; it != m_oContextCommands.End(); ++it)
    {
        if (state.GetHUDState().GetContextCommand(button))
        {
            SetContextCommand(*it.Get(), state.GetHUDState().GetContextCommand(button), state.GetHUDState().GetContextText(button));
        }
        button++;
    }
}

void AGUIInputContext::FireWidgetAction(Toshi::TGUIWidget* widget, Toshi::TGUIWidgetAction* action)
{
    int command = action->GetCommandID();
    if (command)
    {
        ARootStateController::GetRootStateController()->GetCurrentGameState().ProcessCommand(static_cast<AGUICommands::eSimJPCommandEnum>(command), widget);
    }
}

Toshi::TGUIWidgetAction* __stdcall AGUIInputContext::AddWidgetAction(Toshi::TGUIWidget* widget, int action, AGUICommands::eSimJPCommandEnum command)
{
    return widget->AddAction(action, AGUICommands::GetCommandString(command), command);
}

bool AGUIInputContext::PopupContextMenu(Toshi::TGUIWidget* widget)
{
    m_bMenuOpen = true;
    Toshi::TGUIScreen* screen = AGUISystem::GetGUISystem()->GetScreen();
    PGUIMenuTreeItem* item = m_pMenu->GetRootItem()->PGUIMenuTreeItem::FindChildItem(0);
    bool invoked = m_pMenu->InvokeMenu(item, screen->GetPointerPositionX(), screen->GetPointerPositionY());
    if (invoked == true)
    {
        AParkManager::SafePause(true);
        m_pMenuWidget = widget;
    }
    else
    {
        m_bMenuOpen = false;
    }
    return invoked;
}

void AGUIInputContext::SetContextCommand(ContextCommandInfo& info, int command, const Toshi::TLString& text)
{
    ContextButton& button = static_cast<ContextButton&>(info);
    if (!m_bMenuOpen)
    {
        button.m_iCurrentCommand = command;
        button.m_pWidget->SetParameter(button.m_iParameter, text);
        button.m_pWidget->SetState(1, !text.GetLocalisedString().IsEmpty() == true ? 1u : 0u);
        button.m_pMenuItem->GetParameterValues()->SetTLString(text);
        if (!text.GetLocalisedString().IsEmpty() && button.m_iCurrentCommand != 5 && button.m_iCurrentCommand != 4 && button.m_iCurrentCommand != 6)
        {
            button.m_pMenuItem->AddState(4);
        }
        else
        {
            button.m_pMenuItem->RemoveState(4);
        }
    }
}

bool __stdcall AGUIInputContext::OnActionEvent(AGUIInputContext* context, PGUIMenuTree* menu, Toshi::TGUIActionEvent* event)
{
    if (event->m_unk0 == 0)
    {
        PGUIMenuTreeItem* item = menu->GetSelectedItem();
        context->m_pMenu->CancelMenu();
        for (Toshi::TNodeList<ContextCommandInfo>::Iterator it = context->m_oContextCommands.Begin(); it != context->m_oContextCommands.End(); ++it)
        {
            ContextButton* button = static_cast<ContextButton*>(it.Get());
            if (item == button->m_pMenuItem)
            {
                if (button->m_iCurrentCommand)
                {
                    ARootStateController::GetRootStateController()->GetCurrentGameState().ProcessCommand(static_cast<AGUICommands::eSimJPCommandEnum>(button->m_iCurrentCommand), context->m_pMenuWidget);
                }
                break;
            }
        }
        context->m_bMenuOpen = false;
        context->UpdateStatusDisplay();
        AParkManager::SafePause(false);
    }
    else if (event->m_unk0 == 1)
    {
        context->m_pMenu->CancelMenu();
        context->m_bMenuOpen = false;
        context->UpdateStatusDisplay();
        AParkManager::SafePause(false);
    }
    return true;
}
