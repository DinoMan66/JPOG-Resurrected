// AFullScreenDialog: shows the player's money if the dialog has a label for it.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AFullScreenDialog.h"
#include "ADialogClasses.h"
#include "PGUIDialog.h"
#include "TSystem.h"

AFullScreenDialog::AFullScreenDialog(const char* name)
    : AGameDialog(name, static_cast<AGUISystem::DialogLocation>(1), static_cast<AGUIGameHUD::HUDComponents>(0x404A)),
      m_bVibrationWasActive(false)
{
    static Toshi::TLString s_sMoneyFormat = Toshi::TSystem::GetLocale()->Get("FieldFormat_Money");
    if (m_pDialog->FindNamedChild("PlayerCashTotal"))
    {
        m_oFields.InsertTail(new ADialogLabelField("PlayerCashTotal", s_sMoneyFormat));
    }
}
