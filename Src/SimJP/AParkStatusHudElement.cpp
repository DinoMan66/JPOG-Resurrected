// AParkStatusHudElement: the park status part of the HUD.
#include "AParkStatusHudElement.h"
#include "TNewDelete.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TSystem.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AParkStatusHudElement)

void AParkStatusHudElement::Imp_UpdateAesthetics(float deltaTime)
{
}

void AParkStatusHudElement::Imp_Update(float deltaTime)
{
}

Toshi::TListener<AParkStatusHudElement, AParkManager, AParkManager::ParkStateEvent>& AParkStatusHudElement::GetStateChangeListener()
{
    return m_oStateChangeListener;
}

bool __stdcall AParkStatusHudElement::OnStateChange(AParkStatusHudElement* element, AParkManager* parkManager, AParkManager::ParkStateEvent* event)
{
    element->SetVisible(true);
    element->m_pStatusIcon->SetParameter(0, element->m_apStateIcons[event->m_eState]);
    element->f5ae7f0()->Layout(-1, -1);
    element->f5ae7f0()->Pack();
    return true;
}
