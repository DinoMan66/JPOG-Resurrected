// ADinopediaCompanionsDialog: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "ADinopediaCompanionsDialog.h"
#include "TSystem.h"

void ADinopediaCompanionsDialog::UpdatePage()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pHeading->SetParameter(0, locale->Get("Dinopedia_CompanionsH"));
    switch (m_iPage)
    {
    case 0:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_CompanionsIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_CompanionsIntro1"));
        break;
    case 1:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_CompanionsIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_CompanionsIntro2"));
        break;
    case 2:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_CompanionsIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_CompanionsIntro3"));
        break;
    case 3:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_CompanionsIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_CompanionsIntro4"));
        break;
    case 4:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_CompanionsIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_CompanionsIntro5"));
        break;
    case 5:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorWantH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_CompanionsIntro6"));
        break;
    }
    ADinopediaTextDialog::UpdatePage();
}
