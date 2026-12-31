// Z:\Toshi\Source\TKernel\TLocale.cpp - TLocaleChangeEvent and the change of the locale that sends it.
#define TOSHI_API __declspec(dllexport)
#define TOSHI_STRING_DTOR_INLINED
#include "TKernelLocale.h"
#include "TKernelLString.h"

namespace Toshi {

TLocaleChangeEvent::TLocaleChangeEvent(TLocale* locale, TLocaleInfo* info)
{
    m_pLocale = locale;
    m_pLocaleInfo = info;
}

// Loads the text of the locale, when it has a file, and tells the listeners
void TLocale::ChangeLocale(TLocaleInfo* info)
{
    if (!info->GetFileName()->IsEmpty()) {
        Load(m_oPath + info->GetFileName().GetCString());
    }
    m_pCurrentLocaleInfo = info;
    TLocaleChangeEvent event(this, info);
    Throw(event);
}

} // namespace Toshi
