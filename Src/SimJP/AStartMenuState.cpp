// AStartMenuState: the start menu.
#include "AStartMenuState.h"
#include "TNewDelete.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "ALoadSaveState.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AStartMenuState)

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

bool __stdcall AStartMenuState::OnLoadGameResponse(AStartMenuState* menu, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        menu->RemoveChild();
        menu->GetParent()->TransferControl(ALoadSaveState::CreateState(13));
    }
    else
    {
        menu->RemoveSelf();
    }
    return false;
}
