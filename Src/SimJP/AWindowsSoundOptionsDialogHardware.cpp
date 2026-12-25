// AWindowsSoundOptionsDialog: the choice between hardware and software sound.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "AGUICommands.h"
#include "AMessagePopup.h"
#include "AOptions.h"
#include "ARootStateController.h"
#include "ASoundManager.h"
#include "AStateClasses.h"
#include "PGUIListBox.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern ARootStateController* g_84f880;

// The player is told once that the game has to be started again
bool AWindowsSoundOptionsDialog::OnHardwareChange(AWindowsSoundOptionsDialog* dialog, PGUIListBox* listBox, Toshi::PGUIItemChangeEvent* event)
{
    if (dialog->m_pHardwareList->GetSelectedItem() == dialog->m_pHardwareItem)
    {
        ASoundManager::SetHardwareMode(true);
    }
    else
    {
        ASoundManager::SetHardwareMode(false);
    }
    ASoundManager::GetInstance()->SerialiseOptions(*AOptions::GetOptions());
    if (!dialog->m_bRestartNotified)
    {
        ARootState& state = g_84f880->GetCurrentGameState();
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        AMessagePopupState* popup = new AMessagePopupState(Toshi::TLString(), locale->Get("WinVideoOpt_RestartNotify"), true, &AMessagePopup::m_sClass,
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                           false, 60.0f);
        state.TransferControl(popup);
        dialog->m_bRestartNotified = true;
    }
    return true;
}
