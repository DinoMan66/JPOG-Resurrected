// ADinopediaVisionDialog: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "TSystem.h"

void ADinopediaVisionDialog::UpdatePage()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pHeading->SetParameter(0, locale->Get("Dinopedia_VisionH"));
    m_pIntroText->SetParameter(0, locale->Get("Dinopedia_VisionDesc"));
    m_apPointTexts[0]->SetParameter(0, locale->Get("Dinopedia_Vision1"));
    m_apPointTexts[1]->SetParameter(0, locale->Get("Dinopedia_Vision2"));
    m_apPointTexts[2]->SetParameter(0, locale->Get("Dinopedia_Vision3"));
    m_apPointTexts[3]->SetParameter(0, locale->Get("Dinopedia_Vision4"));
}
