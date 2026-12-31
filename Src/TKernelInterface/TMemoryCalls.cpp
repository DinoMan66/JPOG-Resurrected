// TMemory: what depends on the machine; almost nothing on the PC. TMemory.cpp calls these functions out of line.
#define TOSHI_API __declspec(dllexport)
#include "TKernelMisc.h"
#include "TKernelMemory.h"

namespace Toshi {

void __stdcall TMemory::GetHALMemInfo(HALMemInfo& info)
{
    TSystem::MemSet(&info, 0, sizeof(HALMemInfo));
}

unsigned int __stdcall TMemory::GetFreePhysicalMemory()
{
    return 0x8000000;
}

void __stdcall TMemory::DumpSKUMemoryInfo()
{
}

void __stdcall TMemory::DebugPrintHALMemInfoToFile(HALMemInfo& info, TFile* file, const char* title)
{
}

void __stdcall TMemory::DebugPrintHALMemInfo(const char* title)
{
}

void __stdcall TMemory::DebugPrintFreeMemoryAt(const char* title)
{
}

void __stdcall TMemory::DumpAllocationsToFile(TFile* file, MemBlock* block, int flags)
{
}

void __stdcall TMemory::DumpAllocations(MemBlock* block, int flags)
{
}

} // namespace Toshi
