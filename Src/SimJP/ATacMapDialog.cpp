// ATacMapDialog: the park map dialog.
#include "ATacMapDialog.h"
#include "TNewDelete.h"

bool ATacMapDialog::OnDeactivate()
{
    return AFullScreenDialog::OnDeactivate();
}

bool ATacMapDialog::OnActivate()
{
    return AFullScreenDialog::OnActivate();
}

ATacMapDialog::ATacMapDialog()
    : AFullScreenDialog("ATacMapDialog")
{
}

ATacMapDialog::~ATacMapDialog()
{
}
