// AWindowsOptionsDialog: a button for each group of options.
#include "ADialogClasses.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AOptions.h"
#include "AMoviePlayer.h"
#include "AStateClasses.h"
#include "ARootStateController.h"
#include "ARootState.h"
#include "PGUIDialog.h"
#include "PGUIButton.h"
#include "TSystem.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

AWindowsOptionsDialog::AWindowsOptionsDialog()
    : AGameDialog("AWindowsOptionsDialog", static_cast<AGUISystem::DialogLocation>(4), static_cast<AGUIGameHUD::HUDComponents>(0x4604B))
{
    AGUISystem::GetGUISystem();
    Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
}

AWindowsOptionsDialog::~AWindowsOptionsDialog()
{
}

bool AWindowsOptionsDialog::OnActivate()
{
    bool result = AGameDialog::OnActivate();
    ConnectButton(m_oSoundListener, m_pDialog, "Sound", this, OnSoundButtonAction);
    ConnectButton(m_oVideoListener, m_pDialog, "Video", this, OnVideoButtonAction);
    ConnectButton(m_oControlsListener, m_pDialog, "Controls", this, OnControlsButtonAction);
    ConnectButton(m_oCreditsListener, m_pDialog, "Credits", this, OnCreditsButtonAction);
    return result;
}

void AWindowsOptionsDialog::SetGUIDialog(const char* name)
{
    m_pDialog = AGUISystem::GetGUISystem()->GetSkuDialog(name);
    m_pDialog->SetEnabled(true);
}

bool AWindowsOptionsDialog::OnSoundButtonAction(AWindowsOptionsDialog*, PGUIButton*, Toshi::TGUIActionEvent*)
{
    ARootState& state = ARootStateController::GetRootStateController()->GetCurrentGameState();
    if (state.IsA(AFrontEndOptionsState::m_sClass))
    {
        state.TransferControl(new AFrontEndOptionsState(&AWindowsSoundOptionsDialog::m_sClass));
    }
    else if (state.IsA(AModalDialogState::m_sClass))
    {
        state.TransferControl(new AModalDialogState(&AWindowsSoundOptionsDialog::m_sClass));
    }
    return true;
}

bool AWindowsOptionsDialog::OnVideoButtonAction(AWindowsOptionsDialog*, PGUIButton*, Toshi::TGUIActionEvent*)
{
    ARootState& state = ARootStateController::GetRootStateController()->GetCurrentGameState();
    if (state.IsA(AFrontEndOptionsState::m_sClass))
    {
        state.TransferControl(new AFrontEndOptionsState(&AWindowsVideoOptionsDialog::m_sClass));
    }
    else if (state.IsA(AModalDialogState::m_sClass))
    {
        state.TransferControl(new AModalDialogState(&AWindowsVideoOptionsDialog::m_sClass));
    }
    return true;
}

bool AWindowsOptionsDialog::OnControlsButtonAction(AWindowsOptionsDialog*, PGUIButton*, Toshi::TGUIActionEvent*)
{
    ARootState& state = ARootStateController::GetRootStateController()->GetCurrentGameState();
    if (state.IsA(AFrontEndOptionsState::m_sClass))
    {
        state.TransferControl(new AFrontEndOptionsState(&AWindowsControlsOptionsDialog::m_sClass));
    }
    else if (state.IsA(AModalDialogState::m_sClass))
    {
        state.TransferControl(new AModalDialogState(&AWindowsControlsOptionsDialog::m_sClass));
    }
    return true;
}

bool AWindowsOptionsDialog::OnDeactivate()
{
    m_oSoundListener.Disconnect();
    m_oVideoListener.Disconnect();
    m_oControlsListener.Disconnect();
    m_oCreditsListener.Disconnect();
    g_oTheApp.GetRootTask()->GetOptions()->SaveOptions();
    Toshi::AMoviePlayer* moviePlayer = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (moviePlayer)
    {
        moviePlayer->RenderMovie(true);
    }
    return AGameDialog::OnDeactivate();
}

bool __stdcall AWindowsOptionsDialog::OnCreditsButtonAction(AWindowsOptionsDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    ARootState& state = ARootStateController::GetRootStateController()->GetCurrentGameState();
    state.TransferControl(new ACreditsState("FrontEndCredits1"));
    return true;
}
