// ATacMapDialog: the park map dialog.
#include "ATacMapDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ATacMapDialog)

bool ATacMapDialog::OnUpdate(float deltaTime)
{
    return true;
}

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
