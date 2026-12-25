// TGenericPool's constructor. The original file name is not in the binary's strings.
#define TOSHI_API __declspec(dllexport)
#include "TKernelContainers.h"

namespace Toshi {

// The units are at least 4 bytes apart (alignment is a power of two); a block holds a whole number of them
TGenericPool::TGenericPool(int unitSize, int alignment, int blockSize, int maxSize)
{
    if (alignment < 4) {
        alignment = 4;
    }
    unitSize = (unitSize + alignment - 1) & ~(alignment - 1);
    blockSize -= blockSize % unitSize;
    m_iUnitSize = unitSize;
    m_iAlignment = alignment;
    m_iBlockSize = blockSize;
    m_iMaxSize = maxSize;
    m_iTotalSize = 0;
    m_pBlocks = 0;
    m_pFree = 0;
}

} // namespace Toshi
