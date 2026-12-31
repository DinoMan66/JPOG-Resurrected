// AFossilHuntGroundMap: construction (the reticle, the textures of the campsites and teams, and the keys that add and
// remove a team).
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AFossilHuntGroundMap.h"
#include "AGUISystem.h"
#include "PGUIPanel.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "TSystem.h"

AFossilHuntGroundMap::AFossilHuntGroundMap()
    : m_pHuntGround(0)
{
    m_pWidgetInfo = ms_widget_info;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TGUIInterface* gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TGUIStyle* style = gui->FindStyleInstance(pool->Get("tFossilHuntRecticle"));
    m_pReticle = new PGUIPanel;
    m_pReticle->SetStyle(style);
    m_pReticle->SetEnabled(false);
    m_pReticle->SetVisible(true);
    m_pCampsiteUnselected = gui->FindTextureSection(pool->Get("CampsiteUnselected"));
    m_pCampsiteSelected = gui->FindTextureSection(pool->Get("CampsiteSelected"));
    m_pTeamUnavailable = gui->FindTextureSection(pool->Get("TeamUnavailable"));
    m_pTeamAvailable = gui->FindTextureSection(pool->Get("TeamAvailable"));
    AddWidget(m_pReticle, false);
    m_pAddTeamAction = AGUIInputContext::AddWidgetAction(this, 0x1000B, static_cast<AGUICommands::eSimJPCommandEnum>(0x6A));
    m_pRemoveTeamAction = AGUIInputContext::AddWidgetAction(this, 0x1000A, static_cast<AGUICommands::eSimJPCommandEnum>(0x6B));
}
