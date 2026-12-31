// ADinopediaDiseasesDialog::UpdatePage: the pages about the diseases of the dinosaurs.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TGUIWidget.h"
#include "TSystem.h"

void ADinopediaDiseasesDialog::UpdatePage()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TManagedPtr<Toshi::TGUIInterface> guiInterface = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem();
    m_pHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesH"));
    switch (m_iPage)
    {
    case 0:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint3"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesIntro1"));
        break;
    case 1:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint3"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_CompanionsIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesIntro2"));
        break;
    case 2:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint3"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_CompanionsIntroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesIntro3"));
        break;
    case 3:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint3"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesDirectoryH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesDirectoryIntro"));
        break;
    case 4:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseasebumble"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesBumbleH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesBumble"));
        break;
    case 5:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseasebelly"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesBellyH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesBelly"));
        break;
    case 6:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseflu"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesFluH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesFlu"));
        break;
    case 7:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseasetick"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesTickH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesTick"));
        break;
    case 8:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseasegastro"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesGastroH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesGastro"));
        break;
    case 9:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaserabies"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesRabiesH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesRabies"));
        break;
    case 10:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint3"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesTreatH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesTreatIntro"));
        break;
    case 11:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint3"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesTreatH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesTreat1"));
        break;
    case 12:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint3"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesTreatH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesTreat2"));
        break;
    case 13:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint3"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesTreatH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesTreat3"));
        break;
    case 14:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint3"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesTreatH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesTreat4"));
        break;
    case 15:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint3"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesTreatH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesTreat5"));
        break;
    case 16:
        m_apPictures[0] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
        m_apPictures[1] = guiInterface->FindTextureSection(pool->Get("Dinopedia_diseaseint3"));
        m_pTextHeading->SetParameter(0, locale->Get("Dinopedia_DiseasesTreatH"));
        m_pText->SetParameter(0, locale->Get("Dinopedia_DiseasesTreatOutro"));
        break;
    }
    ADinopediaTextDialog::UpdatePage();
}
