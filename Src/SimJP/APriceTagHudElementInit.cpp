// APriceTagHudElement: the price at the cursor.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "APriceTagHudElement.h"
#include "TNewDelete.h"
#include "ALocale.h"
#include "PPropertyValue.h"
#include "AGUISystem.h"
#include "TSystem.h"

bool APriceTagHudElement::Init()
{
    f5ae610(Toshi::TCString("PriceTagHUD"));
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pPriceLabel = f5ae7f0()->FindNamedChild(pool->Get("PriceTagLabel"));
    m_pDescription = f5ae7f0()->FindNamedChild(pool->Get("PriceTagDescription"));
    m_pPriceLabel->SetParameter(0, locale->GetVolatile(L""));
    SetPosition(AGUISystem::SCREEN_MARGIN_LEFT + 40, AGUISystem::SCREEN_MARGIN_TOP);
    SetVisible(false);
    return AHudElement::Init();
}
