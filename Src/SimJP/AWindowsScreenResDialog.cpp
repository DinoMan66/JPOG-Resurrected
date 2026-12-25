// AWindowsScreenResDialog: choosing the screen resolution.
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "AOptionLogic.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "PGUIListBox.h"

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