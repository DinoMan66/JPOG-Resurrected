// ADinopediaSecurityDialog: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADinopediaSecurityDialog.h"
#include "TSystem.h"

void ADinopediaSecurityDialog::UpdatePage()
{
    ADinopediaTextDialog::UpdatePage();
    m_pHeading->SetParameter(0, Toshi::TSystem::GetLocale()->Get("Dinopedia_SecurityH"));
}
