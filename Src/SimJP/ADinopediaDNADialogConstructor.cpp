// ADinopediaDNADialog: its pictures.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADinopediaDNADialog.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "TSystem.h"

ADinopediaDNADialog::ADinopediaDNADialog()
{
    m_iNumPages = 19;
    Toshi::TManagedPtr<Toshi::TGUIInterface> gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem();
    m_apPictures[0] = gui->FindTextureSection(pool->Get("Dinopedia_ambermos"));
    m_apPictures[1] = gui->FindTextureSection(pool->Get("Dinopedia_acroskel"));
}
