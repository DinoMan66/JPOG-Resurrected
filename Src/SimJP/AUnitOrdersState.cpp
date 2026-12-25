// AUnitOrdersState: the state that gives orders to a unit.
#include "AUnitOrdersState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitOrdersState)

void AUnitOrdersState::DoMenuChange(AGUIMenuItem* item)
{
}

bool AUnitOrdersState::DoMenuPreCommand(AGUIMenuItem* item)
{
    return true;
}

void AUnitOrdersState::OnRemoval()
{
    AMenuState::OnRemoval();
}

AMenuState::MenuPosition AUnitOrdersState::GetMenuPosition()
{
    return (MenuPosition)1;
}
