// TProfiler: the order of the summary.
#include "TKernelProfiler.h"

namespace Toshi {

// Those that are already printed come last
bool TProfiler::operator>(TProfiler& other)
{
    if (other.m_unkD8) {
        return true;
    }
    if (m_unkD8) {
        return false;
    }
    if (m_sSortBy == SORT_ELAPSED && m_pParent != other.m_pParent) {
        return reinterpret_cast<unsigned int>(m_pParent) <= 1;
    }
    switch (m_sSortBy) {
    case SORT_ELAPSED:
        if (m_i64Elapsed > other.m_i64Elapsed) {
            return true;
        }
        break;
    case SORT_OWN_TIME:
        if (m_i64Elapsed - m_unk60 > other.m_i64Elapsed - other.m_unk60) {
            return true;
        }
        break;
    case SORT_CALLS:
        if (m_i64CallCount > other.m_i64CallCount) {
            return true;
        }
        break;
    case SORT_AVERAGE:
        if (m_i64Elapsed / m_i64CallCount > other.m_i64Elapsed / other.m_i64CallCount) {
            return true;
        }
        break;
    }
    return false;
}

} // namespace Toshi
