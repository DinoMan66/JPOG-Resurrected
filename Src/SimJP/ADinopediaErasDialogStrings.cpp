// ADinopediaErasDialog: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "ADinopediaErasDialog.h"
#include "TSystem.h"

void ADinopediaErasDialog::UpdatePage()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pHeading->SetParameter(0, locale->Get("Dinopedia_ErasH"));
    switch (m_iPage)
    {
    case 0:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_Eras1H"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_Eras1"));
        break;
    case 1:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_Eras2H"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_Eras2"));
        break;
    case 2:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_Eras3H"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_Eras3"));
        break;
    case 3:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_Eras4H"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_Eras4"));
        break;
    }
    ADinopediaTextDialog::UpdatePage();
}
