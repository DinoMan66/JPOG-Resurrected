// AMiniGameState: shows and hides the elements of the display.
#include "AMiniGameState.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "ARenderer.h"
#include "ARootTask.h"
#include "TGUIScreen.h"

extern AApplication g_oTheApp;

void AMiniGameState::HideHudElements()
{
    if (!m_unk675)
    {
        m_oPaintListener.Disconnect();
    }
    m_oScoreHud.SetVisible(false);
    m_oTimeLeftHud.SetVisible(false);
    m_oStatsHud.SetVisible(false);
    m_oRadarHud.SetVisible(false);
    m_oMouseHud.SetVisible(false);
    SetShootAimHudVisible(false);
    GetMessageHUD()->SetVisible(false);
    m_oUnitSelectionHud.SetVisible(false);
    for (int i = 0; i < 4; i++)
    {
        // The original hides the first one four times
        m_aPhotoHuds->SetVisible(false);
    }
    m_oArrow.SetState(4, false);
    g_oTheApp.GetRootTask()->GetARenderer()->RemoveRenderObject(&m_oArrow);
}

void AMiniGameState::ShowHudElements()
{
    g_oTheApp.GetRootTask()->GetARenderer()->AddRenderObject(&m_oArrow, 0);
    m_oArrow.SetState(4u, 4u);
    m_oScoreHud.SetVisible(m_bShowScore);
    m_oTimeLeftHud.SetVisible(m_bShowTimeLeft);
    m_oStatsHud.SetVisible(m_bShowStats);
    m_oRadarHud.SetVisible(m_bShowRadar);
    m_oMouseHud.SetVisible(m_bShowMouse);
    GetMessageHUD()->SetVisible(m_bShowStats);
    m_oUnitSelectionHud.SetVisible(true);
    m_oPaintListener.Disconnect();
    m_oPaintListener.Connect(g_oTheApp.GetRootTask()->GetGUISystem()->GetScreen()->GetPaintEmitter(), this, OnGUIPaintHandler, 0);
}
