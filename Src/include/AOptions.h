// AOptions (SimJP.exe): the player's settings.
#ifndef AOPTIONS_H
#define AOPTIONS_H
#include "TObject.h"
#include "TPString.h"
#include "TVector.h"

class PProperties;
class PPropertyValue;

using Toshi::TClass;
using Toshi::TObject;

// Thrown after a setting has been written; it names the setting
class AOptionChangeEvent
{
public:
    AOptionChangeEvent(const Toshi::TPCString& name) : m_oName(name) {}

    Toshi::TPCString m_oName;
};

class AOptionLoadEvent
{
};

// Not a TObject: its vtable holds only the destructor.
class __declspec(dllexport) AOptions
{
public:
    AOptions();
    virtual ~AOptions();

    int GetAutoSaveState() const
    {
        return m_iAutoSaveState;
    }
    void SetAutoSaveState(int state)
    {
        m_iAutoSaveState = state;
    }
    PProperties* GetCurrentProperties()
    {
        return m_pCurrentProperties;
    }
    Toshi::TEmitter<AOptions, AOptionChangeEvent>* GetOptionChangeEmitter()
    {
        return &m_oOptionChangeEmitter;
    }
    Toshi::TEmitter<AOptions, AOptionLoadEvent>* GetOptionLoadEmitter()
    {
        return &m_oOptionLoadEmitter;
    }

    // Read and write one named setting.
    bool GetOption(const char* name, bool& value);
    bool GetOption(const char* name, int& value);
    bool GetOption(const char* name, float& value);
    bool GetOption(const char* name, unsigned int* values, const int& count);
    bool GetOption(const char* name, unsigned int& value);
    bool GetOption(const char* name, Toshi::TVector2& value);
    bool GetOption(const char* name, Toshi::TVector3& value);
    bool GetOption(const char* name, Toshi::TPCString& value);
    bool GetOption(const char* name, Toshi::TPWString& value);
    bool GetOption(const char* name, PPropertyValue& value);
    void PutOption(const char* name, const bool& value);
    void PutOption(const char* name, const int& value);
    void PutOption(const char* name, const float& value);
    void PutOption(const char* name, const unsigned int& value);
    void PutOption(const char* name, const Toshi::TPCString& value);
    void PutOption(const char* name, const Toshi::TPWString& value);
    void PutOption(const char* name, const Toshi::TVector2& value);
    void PutOption(const char* name, const Toshi::TVector3& value);
    void PutOption(const char* name, const PPropertyValue& value);
    void PutOption(const char* name, const unsigned int* values, const int& count);

    enum Result { };
    Result SaveOptions();

    /* 0x04 */ Toshi::TEmitter<AOptions, AOptionLoadEvent> m_oOptionLoadEmitter;
    /* 0x10 */ Toshi::TEmitter<AOptions, AOptionChangeEvent> m_oOptionChangeEmitter;

private:
    friend class AInputMap;         // DeserialiseOptions goes through the current group

    /* 0x1C */ int m_iAutoSaveState;
    /* 0x20 */ PProperties* m_pProperties;             // all the options; name: caller (the constructor)
    /* 0x24 */ PProperties* m_pCurrentProperties;

public:
    static AOptions* __stdcall GetOptions()
    {
        return ms_pSingleton;
    }

private:
    static AOptions* ms_pSingleton;
    static const char sm_szOptionsDir[];
    static const char sm_szOptionsName[];

public:
    Result LoadOptions();
    bool GetGroup(char const *);
    bool PutGroup(char const *);

protected:
    Result LoadOptions(int, int, Toshi::TCString const &, Toshi::TCString const &);
    Result SaveOptions(int unk1, int unk2, const Toshi::TCString& directory, const Toshi::TCString& name);

public:
    void CloseGroup();
};

#endif
