// APriceTagHudElement: the price tag shown on the HUD.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "APriceTagHudElement.h"
#include "TNewDelete.h"
#include "ALocale.h"
#include "PPropertyValue.h"
#include "AGUISystem.h"
#include "TSystem.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(APriceTagHudElement)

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

void APriceTagHudElement::SetPriceTagText(unsigned int price, const Toshi::TLString& description)
{
    ALocale::FormatMoney(price, m_pPriceLabel->GetParameter(0).GetTLString().GetVolatileString());
    m_pDescription->SetParameter(0, description);
    f5ae7f0()->Layout(-1, -1);
    f5ae7f0()->Pack();
}

APriceTagHudElement::APriceTagHudElement() : m_pPriceLabel(0), m_unk24(0.0f)
{
}

bool __stdcall APriceTagHudElement::OnMoneyPreview(APriceTagHudElement* element, APlayerInfo* playerInfo, APlayerInfo::MoneyPreviewEvent* event)
{
    if (event->IsActive())
    {
        element->SetVisible(true);
        element->SetPriceTagText(event->GetPreviewValue(), event->GetDescription());
    }
    else
    {
        element->SetVisible(false);
    }
    return true;
}
