// ADinopediaVisitorDialog: its pictures.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADinopediaVisitorDialog.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "TSystem.h"

ADinopediaVisitorDialog::ADinopediaVisitorDialog()
{
    m_iNumPages = 12;
    Toshi::TManagedPtr<Toshi::TGUIInterface> gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem();
    m_apPictures[0] = gui->FindTextureSection(pool->Get("Dinopedia_gates"));
    m_apPictures[1] = gui->FindTextureSection(pool->Get("Dinopedia_vismale1"));
}
