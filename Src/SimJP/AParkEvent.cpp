// AParkEvent: something that happens in the park and waits in the event list for the player.
#include "AParkEvent.h"

// The class is not exported: the constructor is the function at 0x6029A0.
AParkEvent::AParkEvent()
{
    m_pInfo = 0;
    m_fTriggerTime = 0.0f;
    m_pParams = 0;
    m_iNumParams = 0;
    m_bRead = false;
    m_eActionType = static_cast<ActionType>(0);
    m_uiMovieEnum = 11;
}
