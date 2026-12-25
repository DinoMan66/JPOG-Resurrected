// ARootStateController: small functions.
#include "ARootStateController.h"
#include "AToolbarHudElement.h"
#include "AGUISystem.h"
#include "TNewDelete.h"
#include "ARootState.h"
#include "AInputMap.h"

void ARootStateController::SetupToolBarHUD()
{
    m_pToolbarHudElement = new AToolbarHudElement;
    m_pToolbarHudElement->Init();
    AGUISystem::GetGUISystem()->AddHudElement(m_pToolbarHudElement);
}

bool ARootStateController::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    ARootState& state = GetCurrentGameState();
    if (state.ProcessInput(event, map) == true)
    {
        return true;
    }
    if (event->GetEventType() == 0 || event->GetEventType() == 2)
    {
        Toshi::TArray<Toshi::TMap_TPair<int, AGUICommands::eSimJPCommandEnum, Toshi::TComparator<int> > >::Iterator mapping = map->FindInputMapping(event->GetDoodad());
        AGUICommands::eSimJPCommandEnum command = map->GetNextInputMapping(event->GetDoodad(), mapping);
        while (command != -1)
        {
            if (state.ProcessCommand(command, 0) == true)
            {
                return true;
            }
            command = map->GetNextInputMapping(event->GetDoodad(), mapping);
        }
        command = state.InputToCommand(event->GetDoodad());
        if (command != -1 && command != 0)
        {
            return state.ProcessCommand(command, 0);
        }
    }
    return false;
}
