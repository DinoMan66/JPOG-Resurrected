// TMemory: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TKernelMemory.h"

namespace Toshi {

// The block of an allocated node: the top bits of the flags are the block's slot
TMemory::MemBlock* TMemory::GetProcessMemBlock(MemNode* node)
{
    return GetMemManager().m_aSlots[(node->m_uFlags & 0x0FE00000) >> 27].m_pBlock;
}

} // namespace Toshi
