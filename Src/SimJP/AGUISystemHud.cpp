// AGUISystem: the elements of the HUD.
#include "AGUISystem.h"
#include "AHudElement.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "TGUIRectangle.h"
#include "TGUIScreen.h"
#include "TGUIWidget.h"
#include "TScheduler.h"

extern AApplication g_oTheApp;

void AGUISystem::SetHUDVisible(bool visible)
{
    if (!visible && m_bHUDVisible == true)
    {
        m_iHUDState = 2;
        m_fHUDStateTime = g_oTheApp.GetRootTask()->GetScheduler()->GetCurrentTime();
        m_fHUDUpdateTime = m_fHUDStateTime;
    }
    else if (visible == true && (m_iHUDState == 0 || m_iHUDState == 2))
    {
        m_bHUDVisible = true;
        m_iHUDState = 1;
        m_fHUDStateTime = g_oTheApp.GetRootTask()->GetScheduler()->GetCurrentTime();
        m_fHUDUpdateTime = m_fHUDStateTime;
        UpdateHUDComponents();
    }
}

void AGUISystem::AddHudElement(AHudElement* element)
{
    m_oHudElements.InsertTail(element);
    ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    AGUIGameHUD::HUDComponents components = static_cast<AGUIGameHUD::HUDComponents>(0);
    if (m_bHUDVisible)
    {
        components = state.m_oHUDState.GetHUD();
    }
    element->SetHudVisibility(components);
}

void AGUISystem::RemoveHudElement(AHudElement* element)
{
    m_oHudElements.Remove(element);
}

AHudElement* AGUISystem::FindHudElement(const Toshi::TClass* elementClass)
{
    for (Toshi::TNodeList<AHudElement>::Iterator it = m_oHudElements.Begin(); it != m_oHudElements.End(); ++it)
    {
        if (it->IsA(*elementClass))
        {
            return it.Get();
        }
    }
    return 0;
}

void AGUISystem::PositionHudElement(AHudElement* element, BetweenPosition position, int margin, const Toshi::TGUIRectangle& first, const Toshi::TGUIRectangle& second)
{
    Toshi::TGUIRectangle bounds;
    element->GetBBox(bounds);
    if (position == BETWEEN_HORIZONTAL)
    {
        element->SetPosition(first.GetX() + first.GetWidth() + margin, bounds.GetY());
        element->SetSize(second.GetX() - margin * 2 - (first.GetX() + first.GetWidth()), bounds.GetHeight());
    }
    else if (position == BETWEEN_VERTICAL)
    {
        element->SetPosition(bounds.GetX(), first.GetY() + first.GetHeight() + margin);
        element->SetSize(bounds.GetWidth(), second.GetY() - margin * 2 - (first.GetY() + first.GetHeight()));
    }
}

void AGUISystem::PositionHudElement(AHudElement* element, RelativePosition position, int margin, const Toshi::TGUIRectangle& other)
{
    Toshi::TGUIRectangle bounds;
    element->GetBBox(bounds);
    if (position == RELATIVE_ABOVE)
    {
        element->SetPosition(bounds.GetX(), other.GetY() - margin - bounds.GetHeight());
    }
    else if (position == RELATIVE_BELOW)
    {
        element->SetPosition(bounds.GetX(), margin + other.GetY() + other.GetHeight());
    }
    else if (position == RELATIVE_LEFT)
    {
        element->SetPosition(other.GetX() - margin - bounds.GetWidth(), bounds.GetY());
    }
    else if (position == RELATIVE_RIGHT)
    {
        element->SetPosition(margin + other.GetX() + other.GetWidth(), bounds.GetY());
    }
}

void AGUISystem::PositionHudElement(AHudElement* element, AbsolutePosition position)
{
    Toshi::TGUIRectangle bounds;
    element->GetBBox(bounds);
    switch (position)
    {
    case ABSOLUTE_TOP_LEFT:
        element->SetPosition(SCREEN_MARGIN_LEFT, SCREEN_MARGIN_TOP);
        break;
    case ABSOLUTE_TOP_RIGHT:
        element->SetPosition(m_pScreen->GetWidth() - SCREEN_MARGIN_RIGHT - bounds.GetWidth(), SCREEN_MARGIN_TOP);
        break;
    case ABSOLUTE_BOTTOM_LEFT:
        element->SetPosition(SCREEN_MARGIN_LEFT, m_pScreen->GetHeight() - SCREEN_MARGIN_BOTTOM - bounds.GetHeight());
        break;
    case ABSOLUTE_BOTTOM_RIGHT:
        element->SetPosition(m_pScreen->GetWidth() - SCREEN_MARGIN_RIGHT - bounds.GetWidth(), m_pScreen->GetHeight() - SCREEN_MARGIN_BOTTOM - bounds.GetHeight());
        break;
    }
}

void AGUISystem::UpdateHintMessageText(const Toshi::TLString& message)
{
    AHelpMessageHudElement* element = static_cast<AHelpMessageHudElement*>(FindHudElement(&AHelpMessageHudElement::m_sClass));
    if (element)
    {
        element->f5ae2d0(message);
    }
}
