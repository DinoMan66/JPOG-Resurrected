// TLocale: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#define TOSHI_STRING_DTOR_INLINED
#include "TKernelLocale.h"
#include "TKernelLString.h"
#include "TKernelMisc.h"

namespace Toshi {

TLocaleInfo* TLocale::FindLocaleInfo(const char* name)
{
    return FindLocaleInfo(TSystem::GetCStringPool()->Get(name));
}

TLString TLocale::Get(const char* name)
{
    return Get(TSystem::GetCStringPool()->Get(name));
}

TLocalisedString* TLocale::Insert(const char* name, const TPWString& text)
{
    return Insert(TSystem::GetCStringPool()->Get(name), text);
}

} // namespace Toshi
