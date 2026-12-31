// TCString and TWString: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TKernelMisc.h"
#include "TCString.h"

namespace Toshi {

// Debug helper: converts the text into the shared scratch buffer so a debugger can show it as plain characters.
const TWString& TWString::Print() const
{
    // the original inlines GetString(0) here
    const TWChar* text = !IsIndexValid(0) ? 0 : m_pBuffer;
    TSystem::StringUnicodeToChar(TSystem::GetTempCString(), text, 0x400);
    return *this;
}

TCString& TCString::Concat(const TWString& s, int len)
{
    int srcLen = s.Length();
    if (len > srcLen || len == -1) {
        len = srcLen;
    }
    int newLen = m_iStrLen + len;
    int oldLen = m_iStrLen;
    char* oldBuffer = m_pBuffer;
    bool reallocated = AllocBuffer(newLen, false);
    if (reallocated == true) {
        TSystem::StringCopy(m_pBuffer, oldBuffer, -1);
    }
    TSystem::StringUnicodeToChar(m_pBuffer + oldLen, s.GetString(0), len);
    m_pBuffer[newLen] = 0;
    if (reallocated == true && oldLen > 0) {
        tfree(oldBuffer);
    }
    return *this;
}

} // namespace Toshi
