// ADinopediaSpeciesDialog: takes its text out of the shared dialog.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADinopediaSpeciesDialog.h"
#include "PGUIDialog.h"
#include "TLString.h"

ADinopediaSpeciesDialog::~ADinopediaSpeciesDialog()
{
    m_pDialog->FindNamedChild("Length")->SetParameter(0, Toshi::TLString());
}
