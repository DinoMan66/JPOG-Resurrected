// ADinopediaDNADialog: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "ADinopediaDNADialog.h"
#include "TSystem.h"

void ADinopediaDNADialog::UpdatePage()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pHeading->SetParameter(0, locale->Get("Dinopedia_DNAH"));
    switch (m_iPage)
    {
    case 0:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DNAIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DNAIntro1"));
        break;
    case 1:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DNAIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DNAIntro2"));
        break;
    case 2:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_FossilsH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_FossilsInfo"));
        break;
    case 3:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_FossilsH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_AmberInfo"));
        break;
    case 4:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsInfo"));
        break;
    case 5:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsMorrisonH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsMorrison1"));
        break;
    case 6:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsMorrisonH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsMorrison2"));
        break;
    case 7:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsHellCreekH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsHellCreek1"));
        break;
    case 8:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsHellCreekH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsHellCreek2"));
        break;
    case 9:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsJudithH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsJudith1"));
        break;
    case 10:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsJudithH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsJudith2"));
        break;
    case 11:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsTendegaruH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsTendegaru1"));
        break;
    case 12:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsTendegaruH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsTendegaru2"));
        break;
    case 13:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsCheniniH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsChenini1"));
        break;
    case 14:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsCheniniH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsChenini2"));
        break;
    case 15:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsCliffsH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsCliffs1"));
        break;
    case 16:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DigsCliffsH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DigsCliffs2"));
        break;
    case 17:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MappingH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MappingInfo"));
        break;
    case 18:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_MappingH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_MappingInfo2"));
        break;
    }
    ADinopediaTextDialog::UpdatePage();
}
