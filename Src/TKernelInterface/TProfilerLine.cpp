// TProfiler: one line of the summary.
#include <stdio.h>
#include "TKernelProfiler.h"

namespace Toshi {

// The columns that m_sOutputFilter names are left out. The times are in milliseconds.
void TProfiler::Report(int depth)
{
    if (!m_unkD8) {
        m_unkD8 = 1;
        char text[256];
        char place[256];
        float milliseconds = (float)m_i64Elapsed / (float)m_sFrequency * 1000.0f;
        float perProgramTime = 1.0f / (float)m_sProgramTime;
        float totalPercent = (float)m_i64Elapsed * perProgramTime * 100.0f;
        float ownPercent = (float)(m_i64Elapsed - m_unk60) * perProgramTime * 100.0f;
        if (ownPercent == totalPercent) {
            if (m_sSortBy == SORT_ELAPSED) {
                sprintf(text, "|      |%6.2f", ownPercent);
            } else {
                sprintf(text, "|%6.2f|      ", ownPercent);
            }
        } else {
            sprintf(text, "|%6.2f|%6.2f", ownPercent, totalPercent);
        }
        if (m_szParentName) {
            sprintf(place, "%-*.*s(%3d) :", 80, 80, m_szParentName, m_unkE0);
        } else {
            sprintf(place, " ");
        }
        Out(text, place);

        if (!(m_sOutputFilter & 1)) {
            sprintf(text, "|%10.2f", milliseconds);
            Out(text, 0);
        }
        if (!(m_sOutputFilter & 8)) {
            sprintf(text, "|%8I64d", m_i64CallCount);
            Out(text, 0);
        }
        if (!(m_sOutputFilter & 4)) {
            sprintf(text, "|%10.3f", m_i64CallCount != 0 ? milliseconds / (float)m_i64CallCount : 0.0f);
            Out(text, 0);
        }
        Out("|", 0);
        __int64 shortest = m_i64Shortest;
        if (shortest == 0x7FFFFFFFFFFFFFFFi64) {
            shortest = 0;
            m_i64Shortest = 0;
        }
        float perTick = 1.0f / (float)m_sFrequency;
        sprintf(text, "%9.3f|%9.3f|", (float)shortest * perTick * 1000.0f, (float)m_i64Longest * perTick * 1000.0f);
        Out(text, 0);
        for (int i = 0; i < depth; i++) {
            Out("  ", 0);
        }
        sprintf(text, "ID:(%d):", m_iID);
        Out(text, 0);
        Out(m_szName, 0);
        if ((unsigned int)m_pParent > 1) {
            sprintf(text, "(%3.1f%%) PID:%d", m_pParent->m_i64Elapsed > 0 ? (float)m_i64Elapsed / (float)m_pParent->m_i64Elapsed * 100.0f : 0.0f, m_pParent->m_iID);
            Out(text, 0);
        }
        Out("\n", 0);
    }
}

} // namespace Toshi
