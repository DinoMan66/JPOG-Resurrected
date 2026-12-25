// ADinopediaErasDialog: its pictures.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADinopediaErasDialog.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "TSystem.h"

ADinopediaErasDialog::ADinopediaErasDialog()
{
    m_iNumPages = 4;
    Toshi::TManagedPtr<Toshi::TGUIInterface> gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem();
    m_apPictures[0] = gui->FindTextureSection(pool->Get("Dinopedia_benne"));
    m_apPictures[1] = gui->FindTextureSection(pool->Get("Dinopedia_spheno"));
}
