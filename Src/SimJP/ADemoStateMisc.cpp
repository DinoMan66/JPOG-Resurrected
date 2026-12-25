// ADemoState: the player has no control while the demo runs.
#include "AStateClasses.h"
#include "AMissionController.h"
#include "TNewDelete.h"

bool ADemoState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (AMissionController::s_iPauseCount > 0)
    {
        return AGameState::ProcessCommand(command, widget);
    }
    return true;
}

bool ADemoState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    if (AMissionController::s_iPauseCount > 0)
    {
        return AGameState::ProcessInput(event, map);
    }
    return true;
}

void ADemoState::ProcessControllerLoss(Toshi::TInputDevice*)
{
    TransferControl(new ALostControllerState());
}
