// ADinopediaDietDialog: its pictures.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADinopediaDietDialog.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "TSystem.h"

ADinopediaDietDialog::ADinopediaDietDialog()
{
    m_iNumPages = 13;
    Toshi::TManagedPtr<Toshi::TGUIInterface> gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem();
    m_apPictures[0] = gui->FindTextureSection(pool->Get("Dinopedia_carnfeed"));
    m_apPictures[1] = gui->FindTextureSection(pool->Get("Dinopedia_herbfeed"));
}
