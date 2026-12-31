// AHeadOfficeMainDialog: the board room is the background.
#include "ADialogClasses.h"
#include "TSystem.h"

AHeadOfficeMainDialog::AHeadOfficeMainDialog()
    : AFullScreenDialog("AHeadOfficeMainDialog")
{
    Toshi::TSystem::GetCStringPool();
    SetBackgroundPicture("Data/Matlibs/bkg_boardrm.tml");
}
