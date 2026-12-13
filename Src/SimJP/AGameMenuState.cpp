// AGameMenuState: the menu shown during the game.
#include "AGameMenuState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AGameMenuState)

AMenuState::MenuPosition AGameMenuState::GetMenuPosition()
{
    return MENUPOSITION_2;
}
