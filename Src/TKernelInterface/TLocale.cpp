// Z:\Toshi\Source\TKernel\TLocale.cpp - TLocale: the construction and the lookups.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#define TOSHI_STRING_DTOR_INLINED
#define TOSHI_LSTRING_DELETE_INLINED
#define TOSHI_EXPORT_LSTRING
#include "TKernelLocale.h"
#include "TKernelLString.h"
#include "TKernelMisc.h"
#include "TNewDelete.h"

namespace Toshi {

TLocale::TLocale()
    : TEmitter<TLocale, TLocaleChangeEvent>(this), m_iNextTemporaryIndex(0x40000000), m_oNamedStrings(128), m_oNumberedStrings(128, 3000),
      m_oAvailLocaleInfo(10), m_pCurrentLocaleInfo(0)
{
}

void TLocale::ChangeLocale(const char* name)
{
    ChangeLocale(TSystem::GetCStringPool()->Get(name));
}

bool TLocale::IsValid(const char* name)
{
    return IsValid(TSystem::GetCStringPool()->Get(name));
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

// Frees the strings that nothing uses any more: the maps hold the last reference to them
void TLocale::Reset()
{
    for (TMap<TPCString, TLocalisedString*, TPCString::Comparator>::Iterator it = m_oNamedStrings.Begin(); it.IsValid(); ++it) {
        TLocalisedString* string = it->m_oValue;
        if (string != 0 && string->m_iIndex < TEMP_START_INDEX && string->m_iRefCount == 1) {
            string->m_iRefCount--;
            string->Delete();
        }
    }
    for (TMap<int, TLocalisedString*, TComparator<int> >::Iterator number = m_oNumberedStrings.Begin(); number.IsValid(); ++number) {
        TLocalisedString* string = number->m_oValue;
        if (string != 0 && string->m_iIndex < TEMP_START_INDEX && string->m_iRefCount == 1) {
            string->m_iRefCount--;
            string->Delete();
        }
    }
}

// No string when the name is not known
TLString TLocale::Get(const TPCString& name)
{
    bool found = false;
    TMap<TPCString, TLocalisedString*, TPCString::Comparator>::Iterator it = m_oNamedStrings.FindSorted(TMap<TPCString, TLocalisedString*, TPCString::Comparator>::Pair(name, 0), found);
    if (!found) {
        return TLString();
    }
    --it;
    return TLString(it->m_oValue);
}

TLString TLocale::Get(int index)
{
    bool found = false;
    TMap<int, TLocalisedString*, TComparator<int> >::Iterator it = m_oNumberedStrings.FindSorted(TMap<int, TLocalisedString*, TComparator<int> >::Pair(index, 0), found);
    if (!found) {
        return TLString();
    }
    --it;
    return TLString(it->m_oValue);
}

TLString TLocale::GetOptional(const TPCString& name)
{
    bool found = false;
    TMap<TPCString, TLocalisedString*, TPCString::Comparator>::Iterator it = m_oNamedStrings.FindSorted(TMap<TPCString, TLocalisedString*, TPCString::Comparator>::Pair(name, 0), found);
    if (found) {
        --it;
        return TLString(it->m_oValue);
    }
    return TLString();
}

// A temporary string is kept by its text, so that the same text gives the same string
TLString TLocale::GetTemporary(const TWChar* text)
{
    TPWString pooled = TSystem::GetWStringPool()->Get(text);
    TLocalisedString* string = FindTemporary(pooled);
    if (string != 0) {
        return TLString(string);
    }
    string = new TLocalisedString(m_iNextTemporaryIndex, TPCString(), this);
    string->m_oString = pooled;
    m_oNumberedStrings.Insert(m_iNextTemporaryIndex, string);
    m_iNextTemporaryIndex++;
    return TLString(string);
}

TLString TLocale::GetVolatile(const TWChar* text)
{
    TLocalisedString* string = new TLocalisedString(m_iNextTemporaryIndex, TPCString(), this);
    string->m_oString = TSystem::GetWStringPool()->GetVolatile(text);
    m_oNumberedStrings.Insert(m_iNextTemporaryIndex, string);
    m_iNextTemporaryIndex++;
    return TLString(string);
}

// Gives the numbered string its text, and makes it first when it is new
TLocalisedString* TLocale::Insert(int index, const TPWString& text)
{
    TLocalisedString* string;
    TMap<int, TLocalisedString*, TComparator<int> >::Iterator it = m_oNumberedStrings.FindKey(index);
    if (!it.IsValid()) {
        string = new TLocalisedString(index, TPCString(), this);
        m_oNumberedStrings.Insert(index, string);
        string->m_iRefCount++;
    } else {
        string = it->m_oValue;
    }
    string->m_oString = text;
    return string;
}

// Gives the named string its text, and makes it first when it is new
TLocalisedString* TLocale::Insert(const TPCString& name, const TPWString& text)
{
    TLocalisedString* string;
    TMap<TPCString, TLocalisedString*, TPCString::Comparator>::Iterator it = m_oNamedStrings.FindPair(name);
    if (!it.IsValid()) {
        string = new TLocalisedString(-1, name, this);
        m_oNamedStrings.Insert(name, string);
        string->m_iRefCount++;
    } else {
        string = it->m_oValue;
    }
    string->m_oString = text;
    return string;
}

TLocaleInfo* TLocale::AddLocale(const TPCString& name)
{
    TLocaleInfo* info;
    TMap<TPCString, TLocaleInfo*, TPCString::Comparator>::Iterator it = m_oAvailLocaleInfo.FindPair(name);
    if (!it.IsValid()) {
        info = new TLocaleInfo(m_oAvailLocaleInfo.Count(), name, TPCString());
        m_oAvailLocaleInfo.Insert(name, info);
    } else {
        info = it->m_oValue;
    }
    return info;
}

TLocaleInfo* TLocale::FindLocaleInfo(const TPCString& name)
{
    TMap<TPCString, TLocaleInfo*, TPCString::Comparator>::Iterator it = m_oAvailLocaleInfo.FindKey(name);
    if (it.IsValid()) {
        return it->m_oValue;
    }
    return 0;
}

} // namespace Toshi
