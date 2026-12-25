// AUnitSelectionHudElement: the marks around the selected units.
#include "AUnitSelectionHudElement.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "AMiniGameState.h"
#include "ARenderer.h"
#include "ARootTask.h"
#include "AUnit.h"
#include "TGUIDisplayContext.h"
#include "TGUIScreen.h"
#include "TGUIScreenPaintEvent.h"
#include "TGUITextureSection.h"
#include "TNewDelete.h"
#include "TViewport.h"

extern AApplication g_oTheApp;

AUnitSelectionHudElement::AUnitSelectionHudElement() : m_oSelectedItems(10), m_pFont(0)
{
    m_apCorners[0] = 0;
    m_apCorners[1] = 0;
    m_apCorners[2] = 0;
    m_apCorners[3] = 0;
}

AUnitSelectionHudElement::~AUnitSelectionHudElement()
{
}

void AUnitSelectionHudElement::ResetSelection()
{
    for (Toshi::TArray<SelectedItem>::Iterator it = m_oSelectedItems.Begin(); it != m_oSelectedItems.End(); ++it)
    {
        it->m_oUnit = 0;
    }
    m_oSelectedItems.RemoveAll();
    SetVisible(false);
}

// Four corners around the unit on the screen, and the text if there is one.
void AUnitSelectionHudElement::DrawSelectionBoxItem(const SelectedItem& item, Toshi::TGUIDisplayContext& context)
{
    AUnit* unit = AUnit::GetUnitFromProxy(item.m_oUnit);
    if (unit == 0)
    {
        return;
    }
    Toshi::TGUIRectangle rect;
    rect.m_iX = 0;
    rect.m_iY = 0;
    rect.m_iWidth = 0;
    rect.m_iHeight = 0;
    AMiniGameState::GetScreenBBox(unit, rect);

    int size = m_apCorners[0]->GetWidth();
    context.Imp_DrawTextureSection(m_apCorners[0], item.m_oColour, rect.m_iX, rect.m_iY, size, size,
                                   static_cast<Toshi::TGUIAlignment>(3), static_cast<Toshi::TGUIAlignment>(3));
    size = m_apCorners[1]->GetWidth();
    context.Imp_DrawTextureSection(m_apCorners[1], item.m_oColour, rect.m_iX + rect.m_iWidth - size, rect.m_iY, size, size,
                                   static_cast<Toshi::TGUIAlignment>(3), static_cast<Toshi::TGUIAlignment>(3));
    size = m_apCorners[2]->GetWidth();
    context.Imp_DrawTextureSection(m_apCorners[2], item.m_oColour, rect.m_iX, rect.m_iY + rect.m_iHeight - size, size, size,
                                   static_cast<Toshi::TGUIAlignment>(3), static_cast<Toshi::TGUIAlignment>(3));
    size = m_apCorners[3]->GetWidth();
    context.Imp_DrawTextureSection(m_apCorners[3], item.m_oColour, rect.m_iX + rect.m_iWidth - size, rect.m_iY + rect.m_iHeight - size, size, size,
                                   static_cast<Toshi::TGUIAlignment>(3), static_cast<Toshi::TGUIAlignment>(3));
    if (item.m_sText != m_scoEmpty)
    {
        context.DrawLabel(&rect, m_pFont, item.m_oColour, Toshi::TWString(item.m_sText), false);
    }
}

// The marks are only drawn while the element is visible.
void AUnitSelectionHudElement::OnChangeVisibility(bool visible)
{
    m_oPaintListener.Disconnect();
    m_oRenderListener.Disconnect();
    if (visible)
    {
        m_oPaintListener.Connect(AGUISystem::GetGUISystem()->GetScreen()->GetPaintEmitter(), this, OnGuiPaintHandler, 0);
        m_oRenderListener.Connect(&g_oTheApp.GetRootTask()->GetARenderer()->GetViewport()->GetRenderEmitter(), this, OnWorldRender, 0);
    }
}
