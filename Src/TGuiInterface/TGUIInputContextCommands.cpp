// TGUIInputContext: the commands of the context and the doodads that they are mapped to.
#define TGUIINTERFACE_EXPORTS
#include "TGUIInputContext.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIWidgetAction.h"
#include "TGUIWidget.h"
#include "TGUIScreen.h"
#include "TGUIInterface.h"
#include "TGUIActionMap.h"

namespace Toshi {

void TGUIInputContext::AddContextCommand(int command)
{
    m_oContextCommands.InsertTail(new ContextCommandInfo(command));
}

void TGUIInputContext::RemoveContextCommand(int command)
{
    for (TNodeList<ContextCommandInfo>::Iterator it = m_oContextCommands.Begin(); it != m_oContextCommands.End(); ++it)
    {
        if (command == it->m_iCommand)
        {
            delete m_oContextCommands.Remove(it.Get());
            return;
        }
    }
}

bool TGUIInputContext::IsInput(int doodad, int command)
{
    TArray< TMap_TPair<int, int, TComparator<int> > >::Iterator it = m_oInputMap.FindKey(doodad);
    while (it.IsValid() && doodad == it->m_oKey)
    {
        if (command == it->m_oValue)
        {
            return true;
        }
        ++it;
    }
    return false;
}

int TGUIInputContext::GetNextInputMapping(const TInputInterface::InputEvent* event, TArray< TMap_TPair<int, int, TComparator<int> > >::Iterator& it)
{
    if (!it.IsValid() || it->m_oKey != event->GetDoodad())
    {
        return -1;
    }
    int command = it->m_oValue;
    ++it;
    return command;
}

// Shows what each command does in the focused widget: the label of the action map, or else that of the widget's own action
void TGUIInputContext::UpdateStatusDisplay()
{
    if (m_pScreen == 0 || m_pScreen->GetInterface() == 0 || m_pScreen->GetFocusedWidget() == 0) {
        return;
    }
    TGUIActionMap* actionMap = m_pScreen->GetInterface()->GetActionMap();
    unsigned int inputActions = m_pScreen->GetFocusedWidget()->GetWidgetInfo()->GetInputActions();
    for (TNodeList<ContextCommandInfo>::Iterator it = m_oContextCommands.Begin(); it != m_oContextCommands.End(); ++it) {
        unsigned int actions = actionMap->TranslateDoodadToAction(it->m_iCommand) & inputActions;
        if (actions != 0) {
            SetContextCommand(*it.Get(), 0, actionMap->GetActionLabel(actions));
        }
        TDList<TGUIWidgetAction, 0>& widgetActions = m_pScreen->GetFocusedWidget()->GetActionList();
        for (TGUIWidgetAction* action = widgetActions.Head(); action != widgetActions.End(); action = action->Next()) {
            if (it->m_iCommand == action->GetDoodadID() && action->IsEnabled()) {
                SetContextCommand(*it.Get(), action->GetCommandID(), action->GetLabel());
                break;
            }
        }
    }
}

TArray< TMap_TPair<int, int, TComparator<int> > >::Iterator TGUIInputContext::FindInputMapping(const TInputInterface::InputEvent* event)
{
    return m_oInputMap.FindKey(event->GetDoodad());
}

void TGUIInputContext::AddInputMapping(int command, int doodad)
{
    m_oInputMap.Insert(doodad, command);
}

} // namespace Toshi
