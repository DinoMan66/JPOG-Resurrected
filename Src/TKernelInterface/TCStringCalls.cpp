// TWString: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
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

} // namespace Toshi
