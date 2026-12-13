// AFrontEndScenarioState: the front end screen that picks a scenario.
#include "AFrontEndScenarioState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFrontEndScenarioState)

void AFrontEndScenarioState::SetMissionMode(bool enable)
{
    g_84b480 = enable;
}

void AFrontEndScenarioState::Render()
{
}

void AFrontEndScenarioState::OnDeactivate()
{
    AFrontEndDialogState::OnDeactivate();
}

void AFrontEndScenarioState::OnRemoval()
{
    AFrontEndDialogState::OnRemoval();
}

bool AFrontEndScenarioState::OnUpdate(float deltaTime)
{
    return AFrontEndDialogState::OnUpdate(deltaTime);
}
