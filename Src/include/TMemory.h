// Toshi memory + import helpers (reconstructed).
// TKernelInterface.dll exports these; every other Toshi DLL imports them.
//   ?tmalloc@@YGPAXHPADH@Z   void* __stdcall tmalloc(int size, char* file, int line)
//   ?tcalloc@@YGPAXHH@Z      void* __stdcall tcalloc(int count, int size)
//   ?tfree@@YGXPAX@Z         void  __stdcall tfree(void* p)
// The "YG" in the decorated names means __stdcall, which is the default here because
// every Toshi DLL is compiled with -Gz.
#ifndef TMEMORY_H
#define TMEMORY_H

#ifndef TOSHI_API
#define TOSHI_API __declspec(dllimport)     // calls go through the import table: call [__imp_...]
#endif

// Inside TKernelInterface.dll (TOSHI_KERNEL_BUILD) the kernel's classes are exported as a whole, so the compiler
// also emits their implicit and in-class members. Every other module sees plain inline code.
#ifndef TOSHI_EXPORT
#ifdef TOSHI_KERNEL_BUILD
#define TOSHI_EXPORT __declspec(dllexport)
#else
#define TOSHI_EXPORT
#endif
#endif

TOSHI_API void* tmalloc(int size, char* file, int line);
TOSHI_API void* tmemalign(int alignment, int size);
TOSHI_API void* tcalloc(int count, int size);
TOSHI_API void  tfree(void* p);

namespace Toshi {

class TFile;

class TMemory
{
public:
    // Video memory counters of the Direct3D device (0x54 bytes). Only the field at +0x28 is read so far.
    struct HALMemInfo
    {
        int m_unk00[10];
        int m_iUnk28;
        int m_unk2C[10];
    };

    // What GetMemInfo reports about the heap.  names: string (DumpMemInfoToFile)
    struct MemInfo
    {
        unsigned int m_uTotalSize;
        unsigned int m_uTotalFree;
        unsigned int m_uTotalUsed;
        unsigned int m_uHoles;
        unsigned int m_uProcesses;
        unsigned int m_uLargestHole;
        unsigned int m_uLargestProcess;
        unsigned int m_uSmallestHole;
        unsigned int m_uSmallestProcess;
    };

    class MemBlock;

    TOSHI_API static void __stdcall GetMemInfo(MemInfo& info, MemBlock* block);
    TOSHI_API static void __stdcall DumpMemInfo(MemInfo& info);
    TOSHI_API static void __stdcall DumpMemInfoToFile(MemInfo& info, TFile* file);

    TOSHI_API static void __stdcall GetHALMemInfo(HALMemInfo& info);
    TOSHI_API static void __stdcall DebugPrintHALMemInfo(const char* text);
    TOSHI_API static bool __stdcall TestMemIntegrity(MemBlock* block);
};

}

#endif
