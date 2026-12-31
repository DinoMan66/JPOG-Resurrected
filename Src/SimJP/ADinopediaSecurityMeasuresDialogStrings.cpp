// ADinopediaSecurityMeasuresDialog: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "TSystem.h"

void ADinopediaSecurityMeasuresDialog::UpdatePage()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresH"));
    switch (m_iPage)
    {
    case 0:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MeasuresIntro1"));
        break;
    case 1:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MeasuresIntro2"));
        break;
    case 2:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MeasuresIntro3"));
        break;
    case 3:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresOutbreakH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MeasuresOutbreakIntro"));
        break;
    case 4:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresOutbreakH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MeasuresOutbreak1"));
        break;
    case 5:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresOutbreakH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MeasuresOutbreak2"));
        break;
    case 6:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresOutbreakH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MeasuresOutbreak3"));
        break;
    case 7:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresOutbreakH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MeasuresOutbreak4"));
        break;
    case 8:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresOutbreakH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MeasuresOutbreakOutro"));
        break;
    case 9:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresDisaterH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MeasuresDisater1"));
        break;
    case 10:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresDisaterH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MeasuresDisater2"));
        break;
    case 11:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MeasuresDisaterH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MeasuresDisater3"));
        break;
    }
    ADinopediaTextDialog::UpdatePage();
}
