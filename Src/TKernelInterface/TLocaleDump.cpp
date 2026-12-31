// TLocale::Dump: prints every named and numbered string of the locale.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include "TKernelLocale.h"
#include "TKernelLString.h"
#include "TKernelMisc.h"

namespace Toshi {

void TLocale::Dump() const
{
    for (TMap<TPCString, TLocalisedString*, TPCString::Comparator>::Iterator it = m_oNamedStrings.Begin(); it.IsValid(); ++it) {
        TLocalisedString* string = it->m_oValue;
        TWString().Format(L"%s: %s\n", TWString(string->m_oIdentifier->GetString(0)).GetString(0), string->m_oString->GetString(0)).Print();
    }
    for (TMap<int, TLocalisedString*, TComparator<int> >::Iterator number = m_oNumberedStrings.Begin(); number.IsValid(); ++number) {
        TLocalisedString* string = number->m_oValue;
        TWString().Format(L"%d: %s\n", string->m_iIndex, string->m_oString->GetString(0)).Print();
    }
}

} // namespace Toshi
