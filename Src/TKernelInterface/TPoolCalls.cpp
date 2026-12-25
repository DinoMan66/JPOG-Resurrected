// TGenericPool: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TKernelContainers.h"
#include "TMemory.h"

namespace Toshi {

bool TGenericPool::AllocBlock()
{
    int total = m_iBlockSize + m_iTotalSize;
    if (m_iMaxSize == 0 || total <= m_iMaxSize) {
        TBlock* block = (TBlock*)tmalloc(m_iBlockSize + m_iAlignment, 0, -1);
        if (block != 0) {
            block->m_pNext = m_pBlocks;
            m_pBlocks = block;
            m_iTotalSize = total;
            ResetBlock(block);
            return true;
        }
    }
    return false;
}

} // namespace Toshi
