// AMiniHuntingState: keeps the context buttons up to date.
#include "AMiniHuntingState.h"

bool AMiniHuntingState::OnUpdate(float deltaTime)
{
    AMiniGameState::OnUpdate(deltaTime);
    UpdateContextButtons();
    return true;
}
