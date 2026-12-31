// AEndGamePopupState: the message that ends the game.
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AStateClasses.h"
#include "TNewDelete.h"
#include "TLString.h"
#include "TSystem.h"

void AEndGamePopupState::OnSelection(AGUICommands::eSimJPCommandEnum command)
{
    ReturnToExactState(ARootState::m_sClass)->TransferControl(new AFrontEndMainMenuState);
}

AEndGamePopupState::AEndGamePopupState(EndGameReason reason)
    : AMessagePopupState(Toshi::TLString(), Toshi::TLString(), true, static_cast<AGUICommands::eSimJPCommandEnum>(3),
                         static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                         static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TLString heading = locale->Get(0x147A);
    Toshi::TLString message;
    switch (reason)
    {
    case 0:
        message = locale->Get(0x147B);
        break;
    }
    SetHeading(heading);
    SetMessage(message);
}
