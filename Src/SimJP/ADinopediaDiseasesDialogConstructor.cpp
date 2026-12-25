// ADinopediaDiseasesDialog: its pictures.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "TSystem.h"

ADinopediaDiseasesDialog::ADinopediaDiseasesDialog()
{
    m_iNumPages = 17;
    Toshi::TManagedPtr<Toshi::TGUIInterface> gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem();
    m_apPictures[0] = gui->FindTextureSection(pool->Get("Dinopedia_diseaseint1"));
    m_apPictures[1] = gui->FindTextureSection(pool->Get("Dinopedia_diseaseint3"));
}
