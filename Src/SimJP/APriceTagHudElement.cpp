// APriceTagHudElement: the price tag shown on the HUD.
#include "APriceTagHudElement.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APriceTagHudElement)

void APriceTagHudElement::Imp_UpdateAesthetics(float deltaTime)
{
}

void APriceTagHudElement::Imp_Update(float deltaTime)
{
}

Toshi::TListener<APriceTagHudElement, APlayerInfo, APlayerInfo::MoneyPreviewEvent>& APriceTagHudElement::GetMoneyPreviewListener()
{
    return m_oMoneyPreviewListener;
}
