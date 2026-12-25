// AEndGamePopupState: the message that ends the game.
#include "AStateClasses.h"
#include "TNewDelete.h"

void AEndGamePopupState::OnSelection(AGUICommands::eSimJPCommandEnum command)
{
    ReturnToExactState(ARootState::m_sClass)->TransferControl(new AFrontEndMainMenuState);
}