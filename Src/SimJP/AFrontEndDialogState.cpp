// AFrontEndDialogState: the front end state that shows a dialog.
#include "AFrontEndDialogState.h"
#include "TNewDelete.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFrontEndDialogState)

bool AFrontEndDialogState::GetQuitFlag()
{
    return m_bQuit;
}

bool AFrontEndDialogState::OnUpdate(float deltaTime)
{
    return ARootState::OnUpdate(deltaTime);
}

void AFrontEndDialogState::SetQuitFlag(bool quit)
{
    m_bQuit = quit;
}

void AFrontEndDialogState::OnInsertion()
{
    AFrontEndState::OnInsertion();
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    guiSystem->AddDialog(m_pDialog);
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x4008));
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
}

void AFrontEndDialogState::OnRemoval()
{
    if (m_pDialog != 0)
    {
        AGUISystem::GetGUISystem()->RemoveDialog(m_pDialog);
    }
    AFrontEndState::OnRemoval();
}

void AFrontEndDialogState::OnDeactivate()
{
    if (!m_bQuit)
    {
        m_pDialog->SetState(Toshi::TGUIWidget::STATE_VISIBLE, false);
    }
    ARootState::OnDeactivate();
}

void AFrontEndDialogState::OnActivate()
{
    ARootState::OnActivate();
    m_pDialog->SetState(Toshi::TGUIWidget::STATE_VISIBLE, true);
    m_pDialog->RequestFocus();
}
