// AUnitVaccinationOrderPopup: the message when the park is out of money.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AUnitVaccinationOrderPopup.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "TNewDelete.h"
#include "AMessagePopupState.h"
#include "TSystem.h"
#include "ASoundManager.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AUnitVaccinationOrderPopup::DisplayOutOfMoneyDialog()
{
    g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
    AMessagePopupState* popup = new AMessagePopupState(Toshi::TSystem::GetLocale()->Get(0x1082), Toshi::TSystem::GetLocale()->Get(0x1458), true,
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
}
