// TBitArray: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TKernelMisc.h"
#include "TMemory.h"

namespace Toshi {

bool TBitArray::Create(int size, int initialValue)
{
    m_iSize = size;
    m_uFill = (initialValue == 0) ? 0 : 0xffffffff;
    m_pBuffer = (unsigned int*)tmalloc(((size + 31) >> 5) * 4, 0, -1);
    Reset();
    return true;
}

} // namespace Toshi
