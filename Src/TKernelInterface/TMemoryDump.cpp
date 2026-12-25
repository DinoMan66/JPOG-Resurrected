// TMemory::DumpMemInfo. The original file name is not in the binary's strings.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include "TMemory.h"
#include "TCString.h"

namespace Toshi {

static int s_iMemInfoDumps;

// Only counts its calls: the text it made is gone from the release build
void TMemory::DumpMemInfo(MemInfo& info)
{
    TCString text;
    s_iMemInfoDumps++;
}

} // namespace Toshi
