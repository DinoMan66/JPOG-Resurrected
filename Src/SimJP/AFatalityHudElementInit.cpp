// AFatalityHudElement: the popup that counts the dead visitors.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "APopupHudClasses.h"
#include "TSystem.h"

bool AFatalityHudElement::Init()
{
    bool initialised = APopupHudElement::Init();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pMoneyLabel = f5ae7f0()->FindNamedChild(pool->Get("Money"));
    m_pMoneyLabel->SetParameter(0, locale->GetVolatile(L""));
    m_pCountLabel = f5ae7f0()->FindNamedChild(pool->Get("Count"));
    m_pCountLabel->SetParameter(0, locale->GetVolatile(L""));
    return initialised;
}
