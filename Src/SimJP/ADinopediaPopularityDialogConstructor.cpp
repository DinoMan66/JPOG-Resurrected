// ADinopediaPopularityDialog: construction.
#include "ADinopediaPopularityDialog.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "TGUIInterface.h"
#include "TGUIWidget.h"
#include "TSystem.h"

ADinopediaPopularityDialog::ADinopediaPopularityDialog() : ADinopediaDialog("ADinopediaPopularityDialog"), m_unkF4(0)
{
    Toshi::TManagedPtr<Toshi::TGUIInterface> gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem();
    m_apRotationTextures[0] = gui->FindTextureSection(pool->Get("Dinopedia_spino"));
    m_apRotationTextures[1] = gui->FindTextureSection(pool->Get("Dinopedia_trex"));
    m_apRotationTextures[2] = gui->FindTextureSection(pool->Get("Dinopedia_raptor"));
    m_apRotationTextures[3] = gui->FindTextureSection(pool->Get("Dinopedia_brach"));
    m_apRotationTextures[4] = gui->FindTextureSection(pool->Get("Dinopedia_tricera"));
    m_apRotationTextures[5] = gui->FindTextureSection(pool->Get("Dinopedia_acro"));
    m_apRotationTextures[6] = gui->FindTextureSection(pool->Get("Dinopedia_carcha"));
    m_apRotationTextures[7] = gui->FindTextureSection(pool->Get("Dinopedia_allo"));
    m_apRotationTextures[8] = gui->FindTextureSection(pool->Get("Dinopedia_anky"));
    m_apRotationTextures[9] = gui->FindTextureSection(pool->Get("Dinopedia_alberto"));
    m_apRotationTextures[10] = gui->FindTextureSection(pool->Get("Dinopedia_camara"));
    m_apRotationTextures[11] = gui->FindTextureSection(pool->Get("Dinopedia_cory"));
    m_apRotationTextures[12] = gui->FindTextureSection(pool->Get("Dinopedia_edmont"));
    m_apRotationTextures[13] = gui->FindTextureSection(pool->Get("Dinopedia_galli"));
    m_apRotationTextures[14] = gui->FindTextureSection(pool->Get("Dinopedia_homalo"));
    m_apRotationTextures[15] = gui->FindTextureSection(pool->Get("Dinopedia_para"));
    m_apRotationTextures[16] = gui->FindTextureSection(pool->Get("Dinopedia_steg"));
    m_apRotationTextures[17] = gui->FindTextureSection(pool->Get("Dinopedia_cerato"));
    m_apRotationTextures[18] = gui->FindTextureSection(pool->Get("Dinopedia_dilopho"));
    m_apRotationTextures[19] = gui->FindTextureSection(pool->Get("Dinopedia_kentro"));
    m_apRotationTextures[20] = gui->FindTextureSection(pool->Get("Dinopedia_ourano"));
    m_apRotationTextures[21] = gui->FindTextureSection(pool->Get("Dinopedia_pachy"));
    m_apRotationTextures[22] = gui->FindTextureSection(pool->Get("Dinopedia_styrac"));
    m_apRotationTextures[23] = gui->FindTextureSection(pool->Get("Dinopedia_toro"));
    m_apRotationTextures[24] = gui->FindTextureSection(pool->Get("Dinopedia_dryo"));
    m_unk100 = m_pDialog->FindNamedChild("ScrollUp");
    m_unk104 = m_pDialog->FindNamedChild("ScrollDown");
    m_unkA4 = m_pDialog->FindNamedChild("Carn1");
    m_unkA8 = m_pDialog->FindNamedChild("Carn2");
    m_unkAC = m_pDialog->FindNamedChild("Carn3");
    m_unkC0 = m_pDialog->FindNamedChild("Herb1");
    m_unkC4 = m_pDialog->FindNamedChild("Herb2");
    m_unkC8 = m_pDialog->FindNamedChild("Herb3");
    m_unkCC = m_pDialog->FindNamedChild("Herb4");
    m_unkD0 = m_pDialog->FindNamedChild("Herb5");
    m_unkD4 = m_pDialog->FindNamedChild("Herb6");
    m_unkD8 = m_pDialog->FindNamedChild("Herb7");
    m_unkF4 = m_pDialog->FindNamedChild("Description");
    m_unkDC = m_pDialog->FindNamedChild("Star1");
    m_unkE0 = m_pDialog->FindNamedChild("Star2");
    m_unkE4 = m_pDialog->FindNamedChild("Star3");
    m_unkE8 = m_pDialog->FindNamedChild("Star4");
    m_unkEC = m_pDialog->FindNamedChild("Star5");
    m_unkF8 = m_pDialog->FindNamedChild("CarnivoreHeading");
    m_unkFC = m_pDialog->FindNamedChild("HerbivoreHeading");
    m_unk9C = m_pDialog->FindNamedChild("Icon1");
    m_unkA0 = m_pDialog->FindNamedChild("Icon2");
    m_iPage = -1;
    NextPage();
}
