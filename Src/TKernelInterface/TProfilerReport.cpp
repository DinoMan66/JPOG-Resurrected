// TProfiler: the constructor and the report (they call the small members out of line, TU-split rule).
#define TOSHI_API __declspec(dllexport)
#include <windows.h>
#include "TKernelFiles.h"
#include "TKernelProfiler.h"

namespace Toshi {

int TProfiler::m_sOutput;
int TProfiler::m_sOutputFilter;
int TProfiler::m_sCurrentID;
TFile* TProfiler::m_pFile;

TProfiler::TProfiler(char* name, char* parentName, int id)
{
    m_pParent = 0;
    m_unk54 = 0;
    if (name != 0) {
        char* target = m_szName;
        while ((*target++ = *name++) != 0) {
        }
    } else {
        m_szName[0] = 0;
    }
    Reset();
    m_pNext = m_sChainHead;
    m_sChainHead = this;
    m_unkD0 = 0;
    m_unkC8 = 0;
    m_iID = ++m_sCurrentID;
    m_szParentName = parentName;
    m_unkE0 = id;
    QueryPerformanceFrequency((LARGE_INTEGER*)&m_sFrequency);
}

void __stdcall TProfiler::PrintHeader()
{
    Out("------------------------------------------------------\n", "");
    Out("|-Child|Total ", "");
    if (!(m_sOutputFilter & 1)) {
        Out("|Time (ms) ", 0);
    }
    if (!(m_sOutputFilter & 8)) {
        Out("|  Hits  ", 0);
    }
    if (!(m_sOutputFilter & 4)) {
        Out("|Time/call ", 0);
    }
    Out("|   MIN   |   MAX   ", 0);
    Out("| Function    \n", 0);
    Out("------------------------------------------------------\n", "");
}

bool __stdcall TProfiler::Out(char* text, char* format)
{
    if (!(m_sOutput & 1)) {
        return true;
    }
    if (m_pFile != 0) {
        m_pFile->CPrintf("%s", text);
    }
    return true;
}

// Reports the profiler and then every profiler that ran inside it
void __stdcall TProfiler::RecursiveReport(int id)
{
    TProfiler* profiler = GetProfiler(id);
    if (!profiler->m_unkD8) {
        profiler->Report(0);
    }
    for (TProfiler* child = m_sChainHead; child != 0; child = child->m_pNext) {
        if (child->m_pParent != 0 && child->m_pParent->m_iID == id) {
            RecursiveReport(child->m_iID);
        }
    }
}

// Writes the report of all profilers to Profile.txt, the most expensive first, and starts them again
void __stdcall TProfiler::PrintSummary()
{
    QueryPerformanceFrequency((LARGE_INTEGER*)&m_sFrequency);
    TCString name;
    name.Format("Profile.txt");
    TFile* file = TFile::Create(name, 2);
    if (file != 0) {
        file->GetSize();
        file->Seek(0, TFile::TSEEK_END);
    } else {
        file = TFile::Create(name, 10);
    }
    m_pFile = file;
    PrintHeader();
    for (;;) {
        TProfiler* slowest = m_sChainHead;
        for (TProfiler* profiler = m_sChainHead; profiler != 0; profiler = profiler->m_pNext) {
            if (!(*slowest > *profiler)) {
                slowest = profiler;
            }
        }
        if (slowest->m_unkD8) {
            break;
        }
        slowest->Report(0);
    }
    for (TProfiler* reset = m_sChainHead; reset != 0; reset = reset->m_pNext) {
        reset->Reset();
    }
    Out("\n", 0);
    if (file != 0) {
        TFile::Destroy(file);
    }
    TProfilerStarter::m_sLastActive = 0;
}

} // namespace Toshi
