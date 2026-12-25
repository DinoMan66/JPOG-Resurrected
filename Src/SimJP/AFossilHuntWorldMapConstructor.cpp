// AFossilHuntWorldMap: construction (the map in two halves, the reticle and the icons of the hunt grounds).
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AFossilHuntWorldMap.h"
#include "AGUISystem.h"
#include "PGUIPanel.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "TSystem.h"

AFossilHuntWorldMap::AFossilHuntWorldMap()
    : m_pLeftTexture(0),
      m_pRightTexture(0)
{
    m_pWidgetInfo = ms_widget_info;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    Toshi::TGUIInterface* gui = guiSystem->GetGUIInterface();
    Toshi::TGUIStyle* style = gui->FindStyleInstance(pool->Get("tFossilHuntRecticle"));
    m_pReticle = new PGUIPanel;
    m_pReticle->SetStyle(style);
    m_pReticle->SetEnabled(false);
    m_pReticle->SetVisible(true);
    AddWidget(m_pReticle, false);
    m_pLeftTexture = guiSystem->GetGUIInterface()->FindTextureSection(pool->Get("FslHunt_worldmapa"));
    m_pRightTexture = guiSystem->GetGUIInterface()->FindTextureSection(pool->Get("FslHunt_worldmapb"));
    for (int i = 0; i < NUM_ICONS; i++)
    {
        m_apIcons[i] = gui->FindTextureSection(pool->Get(caszIconTextureNames[i]));
    }
}

AFossilHuntWorldMap::AFossilHuntWorldMap(const AFossilHuntWorldMap& other)
    : AFossilHuntRegionMap(other)
{
    m_pWidgetInfo = ms_widget_info;
}

AFossilHuntWorldMap::~AFossilHuntWorldMap()
{
}
