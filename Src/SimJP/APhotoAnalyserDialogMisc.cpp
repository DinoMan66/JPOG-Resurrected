// APhotoAnalyserDialog: small functions.
#include "ADialogClasses.h"
#include "PGUIButton.h"
#include "PGUIDialog.h"
#include "APhotoAlbum.h"
#include "ADialogClasses.h"
#include "ARootStateController.h"
#include "AParkManager.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

bool APhotoAnalyserDialog::OnDeactivate()
{
    bool deactivated = AGameDialog::OnDeactivate();
    DeactivateEvent event;
    m_oDeactivateEmitter.Throw(event);
    m_oAlbumListener.Disconnect();
    m_oCloseListener.Disconnect();
    return deactivated;
}

bool __stdcall APhotoAnalyserDialog::OnAlbumButton(APhotoAnalyserDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    dialog->m_pPhotoAlbum->CacheAllPhotosTextures();
    AModalDialogState* state = new AModalDialogState(&APhotoAlbumDialog::m_sClass);
    static_cast<APhotoAlbumDialog*>(state->GetDialog())->AttachPhotoAlbum(AParkManager::GetPhotoAlbum());
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(state);
    return true;
}

bool APhotoAnalyserDialog::OnActivate()
{
    bool activated = AGameDialog::OnActivate();
    Init();
    ConnectButton(m_oAlbumListener, m_pDialog, "OkButton", this, OnOKButton);
    if (AParkManager::GetPhotoAlbum()->IsPhotoAlbumDialogEnabled())
    {
        ConnectButton(m_oCloseListener, m_pDialog, "AlbumButton", this, OnAlbumButton);
    }
    else
    {
        Toshi::TGUIWidget* button = m_pDialog->FindNamedChild("AlbumButton");
        button->SetState(1, false);
        button->SetState(4, false);
    }
    return activated;
}
