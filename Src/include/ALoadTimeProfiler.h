// ALoadTimeProfiler (SimJP.exe): measures how long the parts of a load take and writes the times to log files. The names of the
// members follow their use in the functions.
#ifndef ALOADTIMEPROFILER_H
#define ALOADTIMEPROFILER_H
#include "TArray.h"
#include "TCString.h"
#include "TDateTime.h"
#include "TKernelInterface.h"

class __declspec(dllexport) ALoadTimeProfiler
{
public:
    // One measured part; parts can be nested.   name: guess
    struct Profile
    {
        Profile(const Toshi::TCString& logFile, const Toshi::TCString& name)
            : m_sLogFile(logFile), m_sName(name), m_fStart(0.0f), m_fEnd(0.0f), m_fDuration(0.0f)
        {
        }

        /* 0x00 */ Toshi::TCString m_sLogFile;
        /* 0x08 */ Toshi::TCString m_sName;
        /* 0x10 */ float m_fStart;
        /* 0x14 */ float m_fEnd;
        /* 0x18 */ float m_fDuration;
    };

    static ALoadTimeProfiler* __stdcall Instance();
    virtual ~ALoadTimeProfiler();
    void ProfileBegin(const Toshi::TCString& logFile, const Toshi::TCString& name);
    void ProfileEnd();
    void SetLogFile(const Toshi::TCString& logFile);
    void FormatFileName(const Toshi::TDateTime& date, const Toshi::TCString& name, Toshi::TCString& fileName);
    void DumpToConsole();
    void DumpToLogFile();

protected:
    ALoadTimeProfiler();

private:
    float _getTime();

    static ALoadTimeProfiler* m_pInstance;

    /* 0x04 */ Toshi::THPTimer* m_pTimer;
    /* 0x08 */ Profile* m_pCurrentProfile;
    /* 0x0C */ int m_iNumOuterProfiles;
    /* 0x10 */ Profile* m_apOuterProfiles[32];
    /* 0x90 */ Toshi::TArray<Toshi::TCString> m_oLogFiles;      // the files that were already created
    /* 0xA0 */ bool m_bDumpToConsole;
};

#endif
