// ADinopediaVisitorDialog: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "ADinopediaVisitorDialog.h"
#include "TSystem.h"

void ADinopediaVisitorDialog::UpdatePage()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pHeading->SetParameter(0, locale->Get("Dinopedia_VisitorH"));
    switch (m_iPage)
    {
    case 0:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_VisitorIntro1"));
        break;
    case 1:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_VisitorIntro2"));
        break;
    case 2:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_VisitorIntro3"));
        break;
    case 3:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorWantH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_VisitorWant1"));
        break;
    case 4:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorWantH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_VisitorWant2"));
        break;
    case 5:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorWantH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_VisitorWant3"));
        break;
    case 6:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorWantH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_VisitorWant4"));
        break;
    case 7:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorNeedH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_VisitorNeed"));
        break;
    case 8:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorFoodH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_VisitorFood"));
        break;
    case 9:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorToiletH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_VisitorToilet"));
        break;
    case 10:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorRestH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_VisitorRest"));
        break;
    case 11:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_VisitorEnvironH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_VisitorEnviron"));
        break;
    }
    ADinopediaTextDialog::UpdatePage();
}
