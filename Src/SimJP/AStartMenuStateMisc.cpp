// AStartMenuState: the menu of a new game.
#include "AStartMenuState.h"
#include "AGUISystem.h"

void AStartMenuState::OnActivate()
{
    AGUISystem::GetGUISystem();
    AMenuState::OnActivate();
}
