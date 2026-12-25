// AParkManagerDialogState: commands.
#include "AStateClasses.h"
#include "PGUIDialog.h"
#include "AGUISystem.h"
#include "AGameDialog.h"

bool AParkManagerDialogState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x1B:
        return true;
    case 0x1C:
        return true;
    }
    return AModalDialogState::ProcessCommand(command, widget);
}

void AParkManagerDialogState::SetDialog(const Toshi::TClass* dialogClass)
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    guiSystem->DeactivateDialog(m_pDialog);
    m_pDialog = guiSystem->GetCachedGameDialog(dialogClass);
    SetAllowExit(true);
    AGUIGameHUD& hudState = m_oHUDState;
    hudState.SetHUD(m_pDialog->GetHUDComponents());
    hudState.SetBackgroundMatLib(m_pDialog->GetBackgroundPicture()->GetString(0));
    guiSystem->ActivateDialog(m_pDialog, m_pDialog->GetLocation());
    m_pDialog->GetGUIDialog()->RequestFocus();
}
