// ADemoState: the player has no control while the demo runs.
#include "AStateClasses.h"
#include "AMissionController.h"
#include "TNewDelete.h"

ADemoState::ADemoState(DEMOMODE mode)
    : m_eMode(mode),
      m_uiActions(0),
      m_fTimeLeft(0.0f),
      m_iStep(0)
{
    const ADemoNode& node = s_aDemoSteps[m_iStep][mode];
    m_uiActions = node.m_uiActions;
    m_fTimeLeft = node.m_fDuration;
}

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
