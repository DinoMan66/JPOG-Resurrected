// AMenuState: a game state that shows a menu.
#include "AMenuState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AMenuState)

bool AMenuState::DoMenuPreCommand(AGUIMenuItem* menuItem)
{
    return true;
}

bool AMenuState::ParentAllowed(ARootState& parent)
{
    return true;
}

void AMenuState::SetMenu(AGUIMenu* menu, AGUIMenuItem* item)
{
    m_pMenu = menu;
    m_pMenuItem = item;
}

void AMenuState::OnRemoval()
{
    ARootState::OnRemoval();
}
