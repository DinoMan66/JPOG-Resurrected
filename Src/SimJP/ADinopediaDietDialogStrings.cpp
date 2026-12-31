// ADinopediaDietDialog: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "ADinopediaDietDialog.h"
#include "TSystem.h"

void ADinopediaDietDialog::UpdatePage()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pHeading->SetParameter(0, locale->Get("Dinopedia_DietH"));
    switch (m_iPage)
    {
    case 0:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DietBasicH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DietBasicInfo"));
        break;
    case 1:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DietVetsH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DietVetsInfo"));
        break;
    case 2:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DietFeedCH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DietFeedCInfo"));
        break;
    case 3:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DietGMH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DietGMInfo"));
        break;
    case 4:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DietMeatH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DietMeatInfo"));
        break;
    case 5:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_ScavengeH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_ScavengeInfo"));
        break;
    case 6:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DietFeedHH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DietFeedHInfo"));
        break;
    case 7:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DietFeedH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DietFeedInfo"));
        break;
    case 8:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DietFloraH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DietFloraInfo"));
        break;
    case 9:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_LargeCarnivores"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DietLCInfo"));
        break;
    case 10:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_SmallCarnivores"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DietSCInfo"));
        break;
    case 11:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_LargeHerbivores"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DietLHInfo"));
        break;
    case 12:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_SmallHerbivores"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DietSHInfo"));
        break;
    }
    ADinopediaTextDialog::UpdatePage();
}
