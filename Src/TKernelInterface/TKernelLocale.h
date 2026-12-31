// Toshi locale classes - kernel-internal declarations. Only what has been reconstructed so far
// (TLocale, TLocaleInfo and TLocalisedString are still to do: see the import stubs in include\TLString.h).
#ifndef TKERNELLOCALE_H
#define TKERNELLOCALE_H

#include "TPString.h"
#include "TMap.h"
#include "TKernelEmitter.h"

namespace Toshi {

class TLocalisedString;
class TLString;

// One available language: its number, name and file name, and how its text is wrapped.
class TLocaleInfo
{
public:
    enum WordBreakStyle
    {
        WORDBREAK_DEFAULT = 0,
        WORDBREAK_JAPANESE = 1
    };

    TOSHI_API TLocaleInfo(int index, const TPCString& name, const TPCString& fileName);
    TOSHI_API TLocaleInfo(const TLocaleInfo& other);
    TOSHI_API ~TLocaleInfo();
    TOSHI_API TLocaleInfo& operator=(const TLocaleInfo& other);
    TOSHI_API TPCString GetName() const;
    TOSHI_API TPCString GetFileName() const { return m_oFileName; }
    TOSHI_API int GetIndex() const;
    TOSHI_API WordBreakStyle GetWordBreakStyle() const;

private:
    /* 0x00 */ int m_iIndex;
    /* 0x04 */ TPCString m_oName;
    /* 0x08 */ TPCString m_oFileName;
    /* 0x0C */ WordBreakStyle m_eWordBreakStyle;
};

// The active locale (only the constructor so far).
class TLocaleChangeEvent;

class __declspec(dllexport) TLocale : public TEmitter<TLocale, TLocaleChangeEvent>
{
public:
    static const int TEMP_START_INDEX;

    TOSHI_API TLocale();
    TOSHI_API bool LoadInfo(const TCString& fileName);
    TOSHI_API TLocaleInfo* GetCurrentLocaleInfo();
    TOSHI_API TLocaleInfo* FindLocaleInfo(const char* name);
    TOSHI_API TLocaleInfo* FindLocaleInfo(const TPCString& name);
    // The locale has to exist
    void ChangeLocale(const TPCString& name) { ChangeLocale(m_oAvailLocaleInfo.FindPair(name)->m_oValue); }
    TOSHI_API void ChangeLocale(TLocaleInfo* info);
    bool IsValid(const TPCString& name)
    {
        bool found = false;
        m_oNamedStrings.FindSorted(TMap<TPCString, TLocalisedString*, TPCString::Comparator>::Pair(name, 0), found);
        return found;
    }
    TOSHI_API bool IsValid(int index);
    TOSHI_API TLString Get(const char* name);
    TOSHI_API TLString Get(const TPCString& name);
    TOSHI_API TLocaleInfo* AddLocale(const TPCString& name);
    TOSHI_API TLocalisedString* Insert(const char* name, const TPWString& text);
    TOSHI_API TLocalisedString* Insert(const TPCString& name, const TPWString& text);
    TOSHI_API TLString GetVolatile(int number);
    TOSHI_API TLString GetTemporary(int number);
    TOSHI_API TLString GetVolatile(const TWChar* name);
    TOSHI_API TLString GetVolatile(const TWString& name);
    TOSHI_API TLString GetTemporary(const TWChar* name);
    TOSHI_API TLString GetTemporary(const TWString& name);
    TOSHI_API TLString Get(int index);
    TOSHI_API TLString GetOptional(const char* name);
    TOSHI_API TLString GetOptional(const TPCString& name);
    TOSHI_API TLString __cdecl Format(const TPCString& name, ...);
    TOSHI_API TLString __cdecl Format(const char* name, ...);
    TOSHI_API TLString __cdecl Format(int index, ...);
    TOSHI_API TLocalisedString* Insert(int index, const TPWString& text);
    TOSHI_API void ChangeLocale(const char* name);
    TOSHI_API bool IsValid(const char* name);
    TOSHI_API void Reset();
    TOSHI_API void Dump() const;


    TOSHI_API const TMap<int, TLocalisedString*, TComparator<int> >& GetNumberedStrings();
    TOSHI_API const TMap<TPCString, TLocalisedString*, TPCString::Comparator>& GetNamedStrings();
    TOSHI_API const TMap<TPCString, TLocaleInfo*, TPCString::Comparator>& GetAvailLocaleInfo();

protected:
    TOSHI_API TLocalisedString* FindTemporary(const TPWString& text);
    TOSHI_API bool Load(const TCString& fileName);
    TOSHI_API void Remove(TLocalisedString& string);

private:
    friend class TLocalisedString;

    /* 0x0C */ int m_iNextTemporaryIndex;      // counts up from TEMP_START_INDEX (GetTemporary, GetVolatile)
    /* 0x10 */ TMap<TPCString, TLocalisedString*, TPCString::Comparator> m_oNamedStrings;
    /* 0x20 */ TMap<int, TLocalisedString*, TComparator<int> > m_oNumberedStrings;
    /* 0x30 */ TMap<TPCString, TLocaleInfo*, TPCString::Comparator> m_oAvailLocaleInfo;
    /* 0x40 */ TCString m_oPath;               // in front of the file name of a locale (ChangeLocale)
    /* 0x48 */ TLocaleInfo* m_pCurrentLocaleInfo;
};

// Sent when the active locale changes. operator= is the compiler-generated one.
class __declspec(dllexport) TLocaleChangeEvent
{
public:
    TLocaleChangeEvent(TLocale* locale, TLocaleInfo* info);

private:
    TLocale* m_pLocale;         // +0x00
    TLocaleInfo* m_pLocaleInfo; // +0x04
};

} // namespace Toshi
#endif
