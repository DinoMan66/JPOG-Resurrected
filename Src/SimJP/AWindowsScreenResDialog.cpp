// AWindowsScreenResDialog: choosing the screen resolution.
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "AOptionLogic.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "PGUIListBox.h"
#include "PGUIButton.h"
#include "TSystem.h"
#include "PGUIDialog.h"

bool AWindowsScreenResDialog::OnAcceptButtonAction(AWindowsScreenResDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    ModeListData* selected = static_cast<ModeListData*>(dialog->m_pModeList->GetSelectedItem());
    if (selected)
    {
        int mode = selected->m_iMode;
        AOptionLogic options;
        if (mode < options.GetEnumeratedModeCount())
        {
            AOptionLogic::AScreenRes resolution;
            options.GetOption(static_cast<AOptionLogic::OPTION>(0), resolution);
            AOptionLogic::ASetupMode setupMode = options.GetEnumeratedMode(mode);
            resolution.m_unk00 = setupMode.m_unk00;
            resolution.m_unk04 = setupMode.m_unk04;
            resolution.m_unk08 = setupMode.m_unk08;
            options.SetOption(static_cast<AOptionLogic::OPTION>(0), resolution);
        }
    }
    static_cast<AWindowsVideoOptionsDialog*>(AGUISystem::GetGUISystem()->GetCachedGameDialog(&AWindowsVideoOptionsDialog::m_sClass))->Update();
    ARootStateController::GetRootStateController()->GetCurrentGameState().RemoveSelf();
    return true;
}

AWindowsScreenResDialog::AWindowsScreenResDialog()
    : AGameDialog("AWindowsScreenResDialog", static_cast<AGUISystem::DialogLocation>(4), static_cast<AGUIGameHUD::HUDComponents>(0x4008))
{
    // The original calls these three and uses none of the results
    AGUISystem::GetGUISystem();
    Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    m_pModeList = static_cast<PGUIListBox*>(m_pDialog->FindNamedChild("ModeList"));
    ConnectButton(m_oAcceptListener, m_pDialog, "AcceptChanges", this, OnAcceptButtonAction);
    ConnectButton(m_oCancelListener, m_pDialog, "Cancel", this, OnCancelButtonAction);
}
