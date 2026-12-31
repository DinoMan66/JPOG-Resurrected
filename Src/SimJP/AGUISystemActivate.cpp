// AGUISystem::ActivateDialog: a game dialog goes on the screen at its place, sized to fit inside the margins.
#include "AGUISystem.h"
#include "AGameDialog.h"
#include "PGUIDialog.h"
#include "TGUIScreen.h"
#include "TMath.h"

bool AGUISystem::ActivateDialog(AGameDialog* dialog, DialogLocation location)
{
    if (dialog->GetList() == &m_oGameDialogs)
    {
        return true;
    }
    PushDialog(location);
    Toshi::TGUIWidget* widget = dialog->GetGUIDialog();
    if (widget->GetParentWidget() != 0)
    {
        return false;
    }
    AddDialog(widget);
    if (location == 5)
    {
        // in the middle of the whole screen
        int width = Toshi::TMath::Min(0x280, m_pScreen->GetWidth());
        int height = Toshi::TMath::Min(0x1E0, m_pScreen->GetHeight());
        widget->SetPosition(Toshi::TMath::Max(0, (m_pScreen->GetWidth() - width) / 2), Toshi::TMath::Max(0, (m_pScreen->GetHeight() - height) / 2));
        widget->SetFixedSize(width, height);
        widget->Layout(-1, -1);
        widget->Pack();
    }
    else if (location == 1)
    {
        // in the middle, inside the screen margins
        int width = Toshi::TMath::Min(0x220, m_pScreen->GetWidth() - (SCREEN_MARGIN_LEFT + SCREEN_MARGIN_RIGHT));
        int height = Toshi::TMath::Min(0x198, m_pScreen->GetHeight() - (SCREEN_MARGIN_TOP + SCREEN_MARGIN_BOTTOM));
        widget->SetPosition(SCREEN_MARGIN_LEFT + Toshi::TMath::Max(0, (m_pScreen->GetWidth() - (SCREEN_MARGIN_LEFT + SCREEN_MARGIN_RIGHT) - width) / 2),
                            SCREEN_MARGIN_TOP + Toshi::TMath::Max(0, (m_pScreen->GetHeight() - (SCREEN_MARGIN_TOP + SCREEN_MARGIN_BOTTOM) - height) / 2));
        widget->SetFixedSize(width, height);
        widget->Layout(-1, -1);
        widget->Pack();
    }
    else if (location == 2)
    {
        // in the middle, inside the screen margins across and the dialog margins down
        int width = Toshi::TMath::Min(0x220, m_pScreen->GetWidth() - (SCREEN_MARGIN_LEFT + SCREEN_MARGIN_RIGHT));
        int height = Toshi::TMath::Min(0x127, m_pScreen->GetHeight() - (DIALOG_MARGIN_TOP + DIALOG_MARGIN_BOTTOM));
        widget->SetPosition(SCREEN_MARGIN_LEFT + Toshi::TMath::Max(0, (m_pScreen->GetWidth() - (SCREEN_MARGIN_LEFT + SCREEN_MARGIN_RIGHT) - width) / 2),
                            DIALOG_MARGIN_TOP + Toshi::TMath::Max(0, (m_pScreen->GetHeight() - (DIALOG_MARGIN_TOP + DIALOG_MARGIN_BOTTOM) - height) / 2));
        widget->SetFixedSize(width, height);
        widget->Layout(-1, -1);
        widget->Pack();
    }
    else if (location == 3)
    {
        // at the right edge
        int width = Toshi::TMath::Min(0x110, m_pScreen->GetWidth() - (SCREEN_MARGIN_RIGHT + SCREEN_MARGIN_LEFT));
        int height = Toshi::TMath::Min(0x127, m_pScreen->GetHeight() - (DIALOG_MARGIN_TOP + DIALOG_MARGIN_BOTTOM));
        widget->SetPosition(m_pScreen->GetWidth() - (SCREEN_MARGIN_RIGHT + width),
                            DIALOG_MARGIN_TOP + Toshi::TMath::Max(0, (m_pScreen->GetHeight() - (DIALOG_MARGIN_TOP + DIALOG_MARGIN_BOTTOM) - height) / 2));
        widget->SetFixedSize(width, height);
        widget->Layout(-1, -1);
        widget->Pack();
    }
    else if (location == 4)
    {
        widget->Layout(-1, -1);
        widget->Pack();
        widget->SetPositionCenter();
    }
    // A dialog's extra panel hangs below its right edge
    Toshi::TGUIWidget* extra = widget->FindNamedChild("ExtraPanel");
    if (extra)
    {
        extra->SetPosition(extra->GetXPos(), widget->GetHeight() + 4);
        extra->SetPosition(widget->GetWidth() - extra->GetWidth(), extra->GetYPos());
    }
    m_oGameDialogs.InsertTail(dialog);
    dialog->OnActivate();
    return true;
}
