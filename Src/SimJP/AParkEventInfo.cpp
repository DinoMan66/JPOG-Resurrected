// AParkEventInfo: what the game knows about one kind of event.
#include "AParkEventSystem.h"

AParkEventInfo::AParkEventInfo()
    : m_aMessages(0), m_aParams(0), m_fInterval(0.0f), m_pDialogClass(0), m_iNumOccurrences(0), m_fNextTime(0.0f)
{
}
