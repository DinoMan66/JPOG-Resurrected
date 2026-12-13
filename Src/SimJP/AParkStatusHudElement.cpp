// AParkStatusHudElement: the park status part of the HUD.
#include "AParkStatusHudElement.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AParkStatusHudElement)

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
