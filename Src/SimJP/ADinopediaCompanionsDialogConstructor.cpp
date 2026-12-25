// ADinopediaCompanionsDialog: its pictures.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADinopediaCompanionsDialog.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "TSystem.h"

ADinopediaCompanionsDialog::ADinopediaCompanionsDialog()
{
    m_iNumPages = 6;
    Toshi::TManagedPtr<Toshi::TGUIInterface> gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem();
    m_apPictures[0] = gui->FindTextureSection(pool->Get("Dinopedia_hatchery"));
    m_apPictures[1] = gui->FindTextureSection(pool->Get("Dinopedia_viewplat"));
}
