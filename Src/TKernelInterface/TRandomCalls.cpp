// TRandom: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "TKernelMisc.h"

namespace Toshi {

unsigned int TRandom::RandRaw()
{
    if (m_iCount-- != 0) {
        return m_aResult[m_iCount];
    }
    Isaac();
    m_iCount = 15;
    return m_aResult[m_iCount];
}

} // namespace Toshi
