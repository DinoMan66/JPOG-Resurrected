// Toshi localised strings - kernel-internal declarations. Only what has been reconstructed so far.
// A TLString is a 4-byte handle to a reference-counted TLocalisedString (count at +0).
#ifndef TKERNELLSTRING_H
#define TKERNELLSTRING_H
#include "TPString.h"
#include "TKernelLocale.h"

namespace Toshi {

// TLString.cpp defines TOSHI_EXPORT_LSTRING: the kernel exports both classes as a whole.
#ifdef TOSHI_EXPORT_LSTRING
#define TOSHI_LSTRING_CLASS __declspec(dllexport)
#else
#define TOSHI_LSTRING_CLASS
#endif

class TLString;

class TOSHI_LSTRING_CLASS TLocalisedString
{
    friend class TLString;
    friend class TLocale;
public:
    TOSHI_API bool IsTemporary() const;
    TOSHI_API const TPWString& GetLocalisedString() const;
    TOSHI_API const TPCString& GetIdentifierString() const;
    TOSHI_API int GetIdentifierInt() const;
    TOSHI_FREELIST_DECLARE()

private:
    TOSHI_API TLocalisedString();
    TOSHI_API TLocalisedString(int index, TPCString identifier, TLocale* locale);
    TOSHI_API ~TLocalisedString();
    TOSHI_API void Delete();

    /* 0x00 */ int m_iRefCount;
    /* 0x04 */ int m_iIndex;
    /* 0x08 */ TPCString m_oIdentifier;
    /* 0x0C */ TPWString m_oString;
    /* 0x10 */ TLocale* m_pLocale;
};

class TOSHI_LSTRING_CLASS TLString
{
public:
    TLString() { m_pData = 0; }
    TLString(TLocalisedString* data)
    {
        m_pData = data;
        if (m_pData) {
            m_pData->m_iRefCount++;
        }
    }
    TLString(const TLString& other)
    {
        m_pData = 0;
        if (other.m_pData) {
            m_pData = other.m_pData;
            if (m_pData) {
                m_pData->m_iRefCount++;
            }
        }
    }
    ~TLString();
    TLString& operator=(const TLString& other)
    {
        TLocalisedString* data = other.m_pData;
        if (m_pData != data) {
            if (m_pData) {
                if (--m_pData->m_iRefCount == 0) {
                    m_pData->Delete();
                }
            }
            m_pData = other.m_pData;
            if (m_pData) {
                m_pData->m_iRefCount++;
            }
        }
        return *this;
    }
    TOSHI_API bool operator<(const TLString& other) const;
    TOSHI_API bool operator!=(const TLString& other) const;
    TOSHI_API bool operator==(const TLString& other) const;
    TOSHI_API int Compare(const TLString& other) const;
    TOSHI_API bool IsTemporary() const;
    TOSHI_API TLocale* GetLocale() const;
    bool IsNull() const { return m_pData == 0; }

    // An empty string when there is no data (the statics ms_wsEmpty / ms_csEmpty are kernel exports).
    const TWString& operator*() const
    {
        return m_pData == 0 ? ms_wsEmpty : m_pData->m_oString.GetWString();
    }
    const TWString* operator->() const
    {
        return m_pData == 0 ? &ms_wsEmpty : &m_pData->m_oString.GetWString();
    }
    operator const TWString*() const
    {
        return m_pData == 0 ? &ms_wsEmpty : &m_pData->m_oString.GetWString();
    }
    const TWString& GetLocalisedString() const
    {
        return m_pData == 0 ? ms_wsEmpty : m_pData->m_oString.GetWString();
    }
    const TCString& GetIdentifierString() const
    {
        return m_pData == 0 ? ms_csEmpty : m_pData->m_oIdentifier.GetCString();
    }
    TWString& GetVolatileString() const { return m_pData->m_oString.GetVolatileWString(); }

    TOSHI_API static const TWString ms_wsEmpty;
    TOSHI_API static const TCString ms_csEmpty;

private:
    void Release()
    {
        if (m_pData) {
            if (--m_pData->m_iRefCount == 0) {
                m_pData->Delete();
            }
        }
        m_pData = 0;
    }

    TLocalisedString* m_pData;
};

// TLString.cpp has the exported copy; the functions of TLocale have it expanded in them.
#ifndef TOSHI_LSTRING_DTOR_NOT_INLINED
inline TLString::~TLString()
{
    if (m_pData) {
        Release();
    }
}
#endif

// TLocale's functions have Delete expanded in them; the exported copies of ~TLString and operator= call it
// (TLocalisedStringDelete.cpp).
#ifdef TOSHI_LSTRING_DELETE_INLINED
inline void TLocalisedString::Delete()
{
    delete this;
}
#endif

} // namespace Toshi
#endif
