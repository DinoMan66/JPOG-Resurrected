// ALoadTimeProfiler: starting and ending a measured part. The functions called from here are in ALoadTimeProfilerDump.cpp.
#include "ALoadTimeProfiler.h"
#include "TMemory.h"
#include "TNewDelete.h"
#include "TSystem.h"

ALoadTimeProfiler* ALoadTimeProfiler::m_pInstance = 0;

ALoadTimeProfiler* ALoadTimeProfiler::Instance()
{
    if (m_pInstance == 0)
    {
        m_pInstance = new ALoadTimeProfiler;
    }
    return m_pInstance;
}

void ALoadTimeProfiler::ProfileBegin(const Toshi::TCString& logFile, const Toshi::TCString& name)
{
    Toshi::TMemory::HALMemInfo memInfo;
    Toshi::TMemory::GetHALMemInfo(memInfo);
    Toshi::TSystem::StringFormat((char*)Toshi::TSystem::GetScratchMem(), "ALoadTimeProfiler::ProfileBegin: '%s' : '%s'",
                                 logFile.GetString(0), name.GetString(0));
    Toshi::TMemory::DebugPrintHALMemInfo((char*)Toshi::TSystem::GetScratchMem());

    if (m_pCurrentProfile != 0)
    {
        m_apOuterProfiles[m_iNumOuterProfiles++] = m_pCurrentProfile;
    }
    m_pCurrentProfile = new Profile(logFile, name);
    m_pCurrentProfile->m_fStart = _getTime();
    if (!m_bDumpToConsole)
    {
        SetLogFile(logFile);
    }
}

void ALoadTimeProfiler::ProfileEnd()
{
    if (m_pCurrentProfile == 0)
    {
        return;
    }
    m_pCurrentProfile->m_fEnd = _getTime();
    m_pCurrentProfile->m_fDuration = m_pCurrentProfile->m_fEnd - m_pCurrentProfile->m_fStart;
    if (m_bDumpToConsole == true)
    {
        DumpToConsole();
    }
    else
    {
        DumpToLogFile();
    }
    delete m_pCurrentProfile;

    if (m_iNumOuterProfiles > 0)
    {
        m_iNumOuterProfiles--;
        if (m_iNumOuterProfiles < 0)
        {
            m_iNumOuterProfiles = 0;
        }
        m_pCurrentProfile = m_apOuterProfiles[m_iNumOuterProfiles];
    }
    else
    {
        m_pCurrentProfile = 0;
    }

    Toshi::TMemory::HALMemInfo memInfo;
    Toshi::TMemory::GetHALMemInfo(memInfo);
    Toshi::TSystem::StringFormat((char*)Toshi::TSystem::GetScratchMem(), "ALoadTimeProfiler::ProfileEnd");
    Toshi::TMemory::DebugPrintHALMemInfo((char*)Toshi::TSystem::GetScratchMem());
}
