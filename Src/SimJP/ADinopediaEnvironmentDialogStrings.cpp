// ADinopediaEnvironmentDialog: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "TSystem.h"

void ADinopediaEnvironmentDialog::UpdatePage()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pHeading->SetParameter(0, locale->Get("Dinopedia_EnvironH"));
    switch (m_iPage)
    {
    case 0:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironIntro1"));
        break;
    case 1:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironIntro2"));
        break;
    case 2:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironSeasonH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironSeason"));
        break;
    case 3:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironWetH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironWet"));
        break;
    case 4:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironDryH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironDry"));
        break;
    case 5:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironDryH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironOutro"));
        break;
    case 6:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironMaintH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironMaintIntro"));
        break;
    case 7:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironMaintCleanH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironMaintClean"));
        break;
    case 8:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironMaintCrowdH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironMaintCrowd"));
        break;
    case 9:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironMaintMaintH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironMaintMaint"));
        break;
    case 10:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironMaintH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironMaintOutro"));
        break;
    case 11:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironTerraH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironTerraIntro1"));
        break;
    case 12:
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_EnvironTerraH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_EnvironTerraIntro2"));
        break;
    }
    ADinopediaTextDialog::UpdatePage();
}
