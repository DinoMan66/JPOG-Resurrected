// ADinopediaSizeDialog: the size of the dinosaur is shown as an icon.
#include "ADinopediaSizeDialog.h"
#include "PGUIDialog.h"

bool ADinopediaSizeDialog::OnActivate()
{
    m_pDialog->FindNamedChild("DinoSizeIcon")->SetVisible(false);
    return ADinopediaDialog::OnActivate();
}
