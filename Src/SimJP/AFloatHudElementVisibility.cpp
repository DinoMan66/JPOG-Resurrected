// AFloatHudElement: the HUD component that shows it.
#include "AFloatHudElement.h"
#include "AParkManager.h"
#include "TGUIScreenPaintEvent.h"

void AFloatHudElement::SetHudVisibility(AGUIGameHUD::HUDComponents components)
{
    SetEnabled((components & 0x40000) != 0);
}

bool AFloatHudElement::OnGUIPaint(AFloatHudElement* element, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event)
{
    if (event->m_iPhase == 0 && !AParkManager::GetParkManager()->IsTimeCritical())
    {
        return element->GUIPaintHandler(screen);
    }
    return true;
}
