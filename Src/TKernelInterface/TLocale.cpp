// Z:\Toshi\Source\TKernel\TLocale.cpp - TLocale: the construction and the lookups.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#define TOSHI_STRING_DTOR_INLINED
#include "TKernelLocale.h"
#include "TKernelLString.h"
#include "TKernelMisc.h"
#include "TNewDelete.h"

namespace Toshi {

TLocale::TLocale()
    : TEmitter<TLocale, TLocaleChangeEvent>(this), m_unk0C(0x40000000), m_oNamedStrings(128), m_oNumberedStrings(128, 3000),
      m_oAvailLocaleInfo(10), m_pCurrentLocaleInfo(0)
{
}

TLocaleInfo* TLocale::FindLocaleInfo(const TPCString& name)
{
    TMap<TPCString, TLocaleInfo*, TPCString::Comparator>::Iterator it = m_oAvailLocaleInfo.FindKey(name);
    if (!it.IsValid()) {
        return 0;
    }
    return it->m_oValue;
}

// The locale has to exist
void TLocale::ChangeLocale(const TPCString& name)
{
    ChangeLocale(m_oAvailLocaleInfo.FindKey(name)->m_oValue);
}

bool TLocale::IsValid(const TPCString& name)
{
    bool found = false;
    m_oNamedStrings.FindSorted(TMap<TPCString, TLocalisedString*, TPCString::Comparator>::Pair(name, 0), found);
    return found;
}

bool TLocale::IsValid(int index)
{
    bool found = false;
    m_oNumberedStrings.FindSorted(TMap<int, TLocalisedString*, TComparator<int> >::Pair(index, 0), found);
    return found;
}

TLString TLocale::GetTemporary(int number)
{
    return GetTemporary(TWString().Format(L"%d", number));
}

TLString TLocale::GetVolatile(int number)
{
    return GetVolatile(TWString().Format(L"%d", number));
}

} // namespace Toshi
