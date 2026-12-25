// Toshi localised strings (stubs; the real classes live in TKernelInterface.dll).
// Imports seen in TInputDXInterface.dll:
//   ?Delete@TLocalisedString@Toshi@@AAEXXZ                       private: void Delete()
//   ??0TWString@Toshi@@QAE@PBD@Z   ??1TWString@Toshi@@QAE@XZ
//   ?GetTemporary@TLocale@Toshi@@QAE?AVTLString@2@ABVTWString@2@@Z
//   ?GetLocale@TSystem@Toshi@@SGPAVTLocale@2@XZ
// TLString is a 4-byte handle to a reference-counted TLocalisedString (count at +0); all of
// its members are inline (the binary has the reference counting written out at each use).
#ifndef TLSTRING_H
#define TLSTRING_H
#include "TMemory.h"
#include "TCString.h"
#include "TPString.h"
#include "TSystem.h"

namespace Toshi {

class TLString;

class TLocalisedString
{
    friend class TLString;
public:
    TOSHI_API bool IsTemporary() const;

    int       m_iRefCount;                      // +0
    int       m_iIndex;                         // +4 numbered string index
    TPCString m_oIdentifier;                    // +8 named string identifier
    TPWString m_oString;                        // +0xC
    int       m_unk10;                          // +0x10 the size is 20: TLString::Compare in SimJP divides by it
private:
    TOSHI_API void Delete();
};

class TLString
{
public:
    TOSHI_EXPORT TLString() { m_pData = 0; }
    TLString(const TLString& o)
    {
        m_pData = 0;
        if (o.m_pData) {
            m_pData = o.m_pData;
            if (m_pData)
                m_pData->m_iRefCount++;
        }
    }
    ~TLString();
    TLString& operator=(const TLString& o);
    bool IsNull() const { return m_pData == 0; }
    // The kernel exports operator*, operator-> and operator const TWString* (??D / ??C / ??B) and
    // GetLocalisedString with this same body: an empty string when there is no data.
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
    // The text itself, which the caller fills in; no test for an empty string. name: guess (as TPCString::GetVolatileCString)
    TWString& GetVolatileString() const { return m_pData->m_oString.GetVolatileWString(); }
    // no test for an empty string: ASaveData::PutValue reads the data directly. name: guess
    const TPCString& GetIdentifier() const { return m_pData->m_oIdentifier; }
    bool IsTemporary() const { return m_pData == 0 ? 0 : m_pData->IsTemporary(); }
    const TCString& GetIdentifierString() const
    {
        return m_pData == 0 ? ms_csEmpty : m_pData->m_oIdentifier.GetCString();
    }
    int GetIndex() const { return m_pData->m_iIndex; }
    bool operator==(const TLString& o) const { return m_pData == o.m_pData; }
    // The kernel's own copy (TKernelLString.h) has the same body; it is inline here (AMissionController::FindMissionForName)
    int Compare(const TLString& o) const { return m_pData - o.m_pData; }

    TOSHI_API static const TWString ms_wsEmpty;
    TOSHI_API static const TCString ms_csEmpty;

private:
    void Release()
    {
        if (m_pData)
        {
            if (--m_pData->m_iRefCount == 0)
                m_pData->Delete();
        }
        m_pData = 0;
    }
    TLocalisedString* m_pData;
};
// Some of the original translation units inline the assignment but call the destructor; their .cpp files define
// TOSHI_LSTRING_DTOR_NOT_INLINED before the includes.
#ifdef TOSHI_LSTRING_DTOR_NOT_INLINED
#define TLSTRING_DTOR_INLINE
#else
#define TLSTRING_DTOR_INLINE TPWSTRING_INLINE
#endif
TLSTRING_DTOR_INLINE TLString::~TLString()
{
    if (m_pData) Release();
}
// The same for the files that call the assignment: they define TOSHI_LSTRING_ASSIGN_NOT_INLINED.
#ifdef TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TLSTRING_ASSIGN_INLINE
#else
#define TLSTRING_ASSIGN_INLINE TPWSTRING_INLINE
#endif
TLSTRING_ASSIGN_INLINE TLString& TLString::operator=(const TLString& o)
{
    TLocalisedString* p = o.m_pData;
    if (m_pData != p)
    {
        if (m_pData)
        {
            if (--m_pData->m_iRefCount == 0)
                m_pData->Delete();
        }
        m_pData = o.m_pData;
        if (m_pData) m_pData->m_iRefCount++;
    }
    return *this;
}


class TLocaleInfo
{
public:
    // The values are the cases of TGUIFont::BreakString
    enum LineBreakRule
    {
        LINEBREAK_EUROPEAN,
        LINEBREAK_JAPANESE
    };

    TPCString GetName() const { return m_oName; }
    LineBreakRule GetLineBreakRule() const { return m_eLineBreakRule; }

private:
    /* 0x00 */ int m_iIndex;
    /* 0x04 */ TPCString m_oName;
    /* 0x08 */ TPCString m_oFileName;
    /* 0x0C */ LineBreakRule m_eLineBreakRule;     // name: caller (TGUIFont::BreakString)
};

class TLocale
{
public:
    TOSHI_API TLString GetTemporary(const TWString& s);
    TOSHI_API TLString GetTemporary(const TWChar* s);
    TOSHI_API TLString GetVolatile(const TWString& s);
    TOSHI_API TLString GetVolatile(int index);
    TOSHI_API TLString GetVolatile(const TWChar* s);
    TOSHI_API TLString Get(const TPCString& name);
    TOSHI_API TLString Get(int index);
    TOSHI_API TLString Get(const char* name);
    TOSHI_API TLString GetOptional(const TPCString& name);
    TOSHI_API TLString GetOptional(const char* name);
    TOSHI_API bool IsValid(const TPCString& name);
    TOSHI_API bool IsValid(int index);
    TOSHI_API bool IsValid(const char* name);
    TLocaleInfo* GetCurrentLocaleInfo() { return m_pCurrentLocaleInfo; }

private:
    /* 0x00 */ unsigned char m_unk00[0x48];     // the base class and the tables: TKernelLocale.h
    /* 0x48 */ TLocaleInfo* m_pCurrentLocaleInfo;
};

} // namespace Toshi
#endif
