// AGameMenuState: the menu shown during the game.
#include "AGameMenuState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AGameMenuState)

AMenuState::MenuPosition AGameMenuState::GetMenuPosition()
{
    return MENUPOSITION_2;
}

bool AGameMenuState::IsPreviewTypeItem(AGUIMenuItem* item)
{
    if (!item || item->GetChildren().Count() != 0 || item->GetType() != 3)
    {
        return false;
    }
    if (item->GetState() & 1)
    {
        return true;
    }
    return false;
}
