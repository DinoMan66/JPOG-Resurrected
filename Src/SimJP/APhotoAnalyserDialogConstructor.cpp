// APhotoAnalyserDialog (SimJP.exe): the constructor.
#include "ADialogClasses.h"

APhotoAnalyserDialog::APhotoAnalyserDialog()
    : AGameDialog("APhotoAnalyserPopup", static_cast<AGUISystem::DialogLocation>(4), static_cast<AGUIGameHUD::HUDComponents>(0x404A)),
      m_oDeactivateEmitter(this), m_pPhotoAlbum(0)
{
}
