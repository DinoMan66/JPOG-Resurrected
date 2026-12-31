// Z:\Toshi\Source\TKernel\TLString.cpp - the reference-counted handle to a localised string.
#define TOSHI_API __declspec(dllexport)
#define TOSHI_EXPORT_LSTRING
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "TKernelLString.h"

namespace Toshi {

TLString::~TLString()
{
    if (m_pData) {
        Release();
    }
}

bool TLString::operator<(const TLString& other) const
{
    return (m_pData - other.m_pData) < 0;
}

bool TLString::operator!=(const TLString& other) const
{
    return m_pData != other.m_pData;
}

bool TLString::operator==(const TLString& other) const
{
    return m_pData == other.m_pData;
}

int TLString::Compare(const TLString& other) const
{
    return m_pData - other.m_pData;
}

bool TLString::IsTemporary() const
{
    return m_pData == 0 ? 0 : m_pData->IsTemporary();
}

TLocale* TLString::GetLocale() const
{
    return IsNull() ? 0 : m_pData->m_pLocale;
}

TLocalisedString::TLocalisedString()
    : m_iRefCount(0), m_iIndex(-1), m_pLocale(0)
{
}

TLocalisedString::TLocalisedString(int index, TPCString identifier, TLocale* locale)
    : m_iRefCount(0), m_iIndex(index), m_oIdentifier(identifier), m_pLocale(locale)
{
}

TLocalisedString::~TLocalisedString()
{
    if (m_pLocale) {
        m_pLocale->Remove(*this);
    }
}

const TPWString& TLocalisedString::GetLocalisedString() const
{
    return m_oString;
}

const TPCString& TLocalisedString::GetIdentifierString() const
{
    return m_oIdentifier;
}

int TLocalisedString::GetIdentifierInt() const
{
    return m_iIndex;
}

} // namespace Toshi
