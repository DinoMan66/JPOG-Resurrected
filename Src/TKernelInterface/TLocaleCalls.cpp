// TLocale: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#define TOSHI_STRING_DTOR_INLINED
#define TOSHI_LSTRING_DELETE_INLINED
#define TOSHI_EXPORT_LSTRING
#include <stdarg.h>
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

const int TLocale::TEMP_START_INDEX = 0x40000000;

TLString TLocale::GetOptional(const char* name)
{
    TPCString pooled = TSystem::GetCStringPool()->GetOptional(name);
    if (pooled.IsEmpty()) {
        return TLString();
    }
    return GetOptional(pooled);
}

// The arguments go on as one va_list, which TWString::Format then takes for the first of them
TLString __cdecl TLocale::Format(const TPCString& name, ...)
{
    TLString format = Get(name);
    TWString text;
    va_list args;
    va_start(args, name);
    text.Format(format->GetString(0), args);
    return GetTemporary(text);
}

TLString __cdecl TLocale::Format(const char* name, ...)
{
    TLString format = Get(name);
    TWString text;
    va_list args;
    va_start(args, name);
    text.Format(format->GetString(0), args);
    return GetTemporary(text);
}

TLString __cdecl TLocale::Format(int index, ...)
{
    TLString format = Get(index);
    TWString text;
    va_list args;
    va_start(args, index);
    text.Format(format->GetString(0), args);
    return GetTemporary(text);
}

TLocalisedString* TLocale::FindTemporary(const TPWString& text)
{
    for (TMap<int, TLocalisedString*, TComparator<int> >::Iterator it(m_oNumberedStrings); it.IsValid(); ++it) {
        TLocalisedString* string = it->m_oValue;
        if (string->m_iIndex >= TEMP_START_INDEX && string->m_oString == text) {
            return string;
        }
    }
    return 0;
}

} // namespace Toshi
