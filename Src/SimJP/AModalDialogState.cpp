// AModalDialogState: the state shown while a modal dialog is open.
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AModalDialogState.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGUISystem.h"
#include "AGameDialog.h"
#include "PGUIDialog.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS(AModalDialogState)

bool AModalDialogState::ParentAllowed(ARootState& parent)
{
    return true;
}

bool AModalDialogState::OnUpdate(float deltaTime)
{
    return true;
}

void AModalDialogState::OnDeactivate()
{
    PlayTransitionSound(2);
    ARootState::OnDeactivate();
}

void AModalDialogState::OnRemoval()
{
    g_oApplication.GetRootTask()->GetGUISystem()->DeactivateDialog(m_pDialog);
    ARootState::OnRemoval();
}

void AModalDialogState::OnActivate()
{
    ARootState::OnActivate();
    PlayTransitionSound(2);
    PGUIDialog* dialog = m_pDialog->m_pDialog;
    if (!dialog->IsState(Toshi::TGUIWidget::STATE_FOCUSED))
    {
        dialog->RequestFocus();
    }
}

AModalDialogState::AModalDialogState(const Toshi::TClass* dialogClass)
{
    m_pDialog = g_oTheApp.GetRootTask()->GetGUISystem()->GetCachedGameDialog(dialogClass);
}

void AModalDialogState::OnInsertion()
{
    ARootState::OnInsertion();
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(6), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    m_oHUDState.SetHUD(m_pDialog->GetHUDComponents());
    m_oHUDState.SetBackgroundMatLib(m_pDialog->GetBackgroundPicture()->GetString(0));
    g_oTheApp.GetRootTask()->GetGUISystem()->ActivateDialog(m_pDialog, m_pDialog->GetLocation());
}
