// TFreeList: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TFreeList.h"

namespace Toshi {

TFreeList::TFreeList(int blockSize, int initial, int grow, char* name)
{
    m_iCapacity = 0;
    m_iBlockSize = blockSize;
    m_pFree = 0;
    m_pBlocks = 0;
    m_iGrowSize = grow > 0 ? grow : 8;
    SetCapacity(initial);
}

} // namespace Toshi
