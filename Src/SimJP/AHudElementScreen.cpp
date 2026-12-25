// AHudElement and AWidgetHudElement: the small getters that other files call.
#include "AHudElement.h"
#include "AGUISystem.h"
#include "TGUIScreen.h"

int AHudElement::f5ae8a0() const
{
    return AGUISystem::GetGUISystem()->GetScreen()->GetHeight();
}

int AHudElement::f5ae8c0() const
{
    return AGUISystem::GetGUISystem()->GetScreen()->GetWidth();
}

Toshi::TGUIWidget* AWidgetHudElement::f5ae7f0()
{
    return m_pWidget;
}
