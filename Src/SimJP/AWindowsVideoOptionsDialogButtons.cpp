// AWindowsVideoOptionsDialog: its buttons.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "AMessagePopupState.h"
#include "AModalDialogState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AStateClasses.h"
#include "PGUIButton.h"
#include "PGUIDialog.h"
#include "TNewDelete.h"
#include "TSystem.h"

// A new screen size needs a restart; the player is told so once
bool AWindowsVideoOptionsDialog::OnAction(PGUIButton* sender, Toshi::TGUIActionEvent* event)
{
    if (sender == m_pScreenResButton)
    {
        ARootState& state = ARootStateController::GetRootStateController()->GetCurrentGameState();
        if (state.IsA(AFrontEndOptionsState::m_sClass))
        {
            state.TransferControl(new AFrontEndOptionsState(&AWindowsScreenResDialog::m_sClass));
        }
        else if (state.IsA(AModalDialogState::m_sClass))
        {
            state.TransferControl(new AModalDialogState(&AWindowsScreenResDialog::m_sClass));
        }
        if (!m_bRestartNoticeShown)
        {
            m_bRestartNoticeShown = true;
            ARootState& current = ARootStateController::GetRootStateController()->GetCurrentGameState();
            Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
            AMessagePopupState* popup = new AMessagePopupState(Toshi::TLString(), locale->Get("WinVideoOpt_RestartNotify"), true, &AMessagePopup::m_sClass,
                                                               static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                               static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                               false, 60.0f);
            current.TransferControl(popup);
        }
    }
    else if (sender == m_pAcceptButton)
    {
        ARootTask::SerialiseOptions();
        ARootStateController::GetRootStateController()->GetCurrentGameState().RemoveSelf();
    }
    else if (sender == m_pCancelButton)
    {
        ProcessCommand(static_cast<AGUICommands::eSimJPCommandEnum>(4), m_pDialog);
    }
    return true;
}
