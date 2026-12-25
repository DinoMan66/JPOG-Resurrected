// APhotoAlbumDialog
#include "ADialogClasses.h"
#include "PGUIDialog.h"
#include "APhotoAlbum.h"

void APhotoAlbumDialog::ScheduleDeletion()
{
    m_unkE4 = 3;
}

// Photos marked for deletion are deleted a few updates later
bool APhotoAlbumDialog::OnUpdate(float)
{
    if (m_unkE4 > 0)
    {
        m_unkE4--;
        if (m_unkE4 == 0)
        {
            m_pPhotoAlbum->RunScheduledDeletions();
            m_unkE4 = -1;
        }
    }
    return true;
}

void APhotoAlbumDialog::SetPhotoPriceLabel(int price)
{
    Toshi::TWString text;
    text.Format(L"%i", price);
    SetStringField(m_pLabel, text, 0);
}

bool APhotoAlbumDialog::OnToggleSaveEvent(APhotoAlbumDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    const int& index = dialog->m_unk64;
    APhotoAlbum* photoAlbum = dialog->m_pPhotoAlbum;
    if (photoAlbum->PhotoCount() >= dialog->m_unk64)
    {
        photoAlbum->SetSaveable(index, button->IsState(0x40));
        dialog->m_pDialog->FindNamedChild("DeleteButton")->SetEnabled(!button->IsState(0x40));
    }
    return true;
}
