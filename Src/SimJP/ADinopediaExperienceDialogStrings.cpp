// ADinopediaExperienceDialog: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "TSystem.h"

void ADinopediaExperienceDialog::UpdatePage()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pHeading->SetParameter(0, locale->Get("Dinopedia_ExperH"));
    switch (m_iPage)
    {
    case 0:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_ExperIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_ExperIntro"));
        break;
    case 1:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_ExperIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_ExperIntro2"));
        break;
    case 2:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_ExperViolentH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_ExperViolent"));
        break;
    case 3:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_ExperAuthenticH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_ExperAuthentic"));
        break;
    case 4:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_ExperNViolentH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_ExperNViolent"));
        break;
    case 5:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_ExperOutroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_ExperOutro"));
        break;
    case 6:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_ExperCrueltyH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_ExperCruelty1"));
        break;
    case 7:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_ExperCrueltyH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_ExperCruelty2"));
        break;
    }
    ADinopediaTextDialog::UpdatePage();
}
