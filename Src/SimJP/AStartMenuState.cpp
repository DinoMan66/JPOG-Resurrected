// AStartMenuState: the start menu.
#include "AStartMenuState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AStartMenuState)

void AStartMenuState::DoMenuChange(AGUIMenuItem* item)
{
}

void AStartMenuState::GenerateDebugMenu()
{
}

void AStartMenuState::OnDeactivate()
{
    AMenuState::OnDeactivate();
}

AMenuState::MenuPosition AStartMenuState::GetMenuPosition()
{
    return (MenuPosition)0;
}
