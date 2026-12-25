// ALoadTimeProfiler: the log files and the output of the measured times.
#include "ALoadTimeProfiler.h"
#include "TFile.h"
#include "TNewDelete.h"

// the first time that is written to a log file goes below a heading
static bool s_bWriteHeading = true;

ALoadTimeProfiler::ALoadTimeProfiler()
    : m_pTimer(0), m_pCurrentProfile(0), m_iNumOuterProfiles(0), m_oLogFiles(10)
{
    m_pTimer = new Toshi::THPTimer;
    m_bDumpToConsole = false;
}

ALoadTimeProfiler::~ALoadTimeProfiler()
{
    delete m_pTimer;
    m_pTimer = 0;
}

float ALoadTimeProfiler::_getTime()
{
    m_pTimer->Update();
    return m_pTimer->GetCurrent();
}

// Creates a log file, unless this was done before.
void ALoadTimeProfiler::SetLogFile(const Toshi::TCString& logFile)
{
    bool isKnown = false;
    for (Toshi::TArray<Toshi::TCString>::Iterator it = m_oLogFiles.Begin(); it != m_oLogFiles.End(); ++it)
    {
        if (*it == logFile)
        {
            isKnown = true;
        }
    }
    if (!isKnown)
    {
        Toshi::TFile* file = Toshi::TFile::Create(logFile, Toshi::TFile::FileMode_CreateNew);
        if (file != 0)
        {
            file->CPrintf("Test String.\n\n");
            Toshi::TFile::Destroy(file);
            m_oLogFiles.Add(logFile);
        }
    }
}

void ALoadTimeProfiler::FormatFileName(const Toshi::TDateTime& date, const Toshi::TCString& name, Toshi::TCString& fileName)
{
    fileName.Format("%d%d%d_%d%d_%s", date.day, date.month, date.year, date.hour, date.minute, name.GetString(0));
}

// Only builds the indented name; the output itself is not in the release version.
void ALoadTimeProfiler::DumpToConsole()
{
    int depth = m_iNumOuterProfiles;
    Toshi::TCString name(m_pCurrentProfile->m_sName);
    if (depth > 0)
    {
        for (int i = 0; i < depth; i++)
        {
            name = "   " + name;
        }
    }
}

void ALoadTimeProfiler::DumpToLogFile()
{
    if (m_pCurrentProfile->m_sLogFile != "")
    {
        Toshi::TFile* file = Toshi::TFile::Create(m_pCurrentProfile->m_sLogFile, 2);
        if (file != 0)
        {
            file->Seek(0, Toshi::TFile::TSEEK_END);
            if (s_bWriteHeading == true)
            {
                file->CPrintf("LoadTime\tProfile Name\n");
                file->CPrintf("------------------------------------\n\n");
                s_bWriteHeading = false;
            }
            int depth = m_iNumOuterProfiles;
            Toshi::TCString name(m_pCurrentProfile->m_sName);
            if (depth > 0)
            {
                for (int i = 0; i < depth; i++)
                {
                    name = "   " + name;
                }
            }
            file->CPrintf("%f", m_pCurrentProfile->m_fDuration);
            file->CPrintf("\t%s\n", name.GetString(0));
            Toshi::TFile::Destroy(file);
        }
    }
}
