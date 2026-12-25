// APhotoAlbumDialog: opening and closing the album.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "TGUIWidget.h"
#include "TNewDelete.h"
#include "TGUITextureSection.h"
#include "PGUIDialog.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "APhotoAlbum.h"
#include "ARootTask.h"
#include "TGUIInterface.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

APhotoAlbumDialog::APhotoAlbumDialog()
    : AGameDialog("APhotoAlbumDialog", static_cast<AGUISystem::DialogLocation>(4), static_cast<AGUIGameHUD::HUDComponents>(0x404A)),
      m_unk64(0),
      m_unk68(0),
      m_unk6C(0),
      m_pPhotoAlbum(0),
      m_pLabel(0),
      m_unkE4(-1)
{
    sm_pPhotoTextureSection = 0;
    sm_pEmptyTextureSection = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTextureSection(Toshi::TSystem::GetCStringPool()->Get("BlankBlack"));
    m_pPhotoIcon = m_pDialog->FindNamedChild("PhotoTextureIcon");
}

bool APhotoAlbumDialog::OnDeactivate()
{
    AGameDialog::OnDeactivate();
    if (sm_pPhotoTextureSection)
    {
        g_oTheApp.GetRootTask()->GetGUISystem()->GetGUIInterface()->DeleteTextureSection(sm_pPhotoTextureSection);
        sm_pPhotoTextureSection = 0;
    }
    m_oSliderListener.Disconnect();
    m_oResetListener.Disconnect();
    m_oListenerD0.Disconnect();
    m_pPhotoAlbum->RunScheduledDeletions();
    return true;
}

// Shows a photo, or an empty picture when there is none.
void APhotoAlbumDialog::PointTextureSectionToPhotoTexture(const short& textureID)
{
    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    if (textureID != -1)
    {
        if (sm_pPhotoTextureSection)
        {
            guiSystem->GetGUIInterface()->DeleteTextureSection(sm_pPhotoTextureSection);
            sm_pPhotoTextureSection = 0;
        }
        sm_pPhotoTextureSection = new Toshi::TGUITextureSection(textureID, pool->Get("APhotoAlbumDialog_NoPhoto"), 0, 0, 128, 128, 0, false, false, false);
        guiSystem->GetGUIInterface()->AddTextureSection(sm_pPhotoTextureSection);
        m_pPhotoIcon->SetParameter(0, sm_pPhotoTextureSection);
    }
    else
    {
        m_pPhotoIcon->SetParameter(0, sm_pEmptyTextureSection);
    }
}
