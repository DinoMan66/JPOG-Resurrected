// TMemory: writes what GetMemInfo reports. The original file name is not in the binary's strings.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include "TMemory.h"
#include "TCString.h"
#include "TFile.h"

namespace Toshi {

static int s_iMemInfoDumps;

// Only counts its calls: the text it made is gone from the release build
void TMemory::DumpMemInfo(MemInfo& info)
{
    TCString text;
    s_iMemInfoDumps++;
}

void TMemory::DumpMemInfoToFile(MemInfo& info, TFile* file)
{
    TCString text;
    file->CPrintf("TMemory: Memory Info Dump [%d]:\n{\n", s_iMemInfoDumps);
    file->CPrintf("Total Size=%d\n", info.m_uTotalSize);
    file->CPrintf("Total Free=%d\n", info.m_uTotalFree);
    file->CPrintf("Total Used=%d\n", info.m_uTotalUsed);
    file->CPrintf("Total Holes=%d\n", info.m_uHoles);
    file->CPrintf("Total Processes=%d\n", info.m_uProcesses);
    file->CPrintf("Largest Hole=%d\n", info.m_uLargestHole);
    file->CPrintf("Largest Process=%d\n", info.m_uLargestProcess);
    file->CPrintf("Smallest Hole=%d\n", info.m_uSmallestHole);
    file->CPrintf("Smallest Process=%d\n", info.m_uSmallestProcess);
    file->CPrintf("}\n");
    s_iMemInfoDumps++;
}

} // namespace Toshi
