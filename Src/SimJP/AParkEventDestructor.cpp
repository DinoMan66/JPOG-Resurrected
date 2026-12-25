// AParkEvent: the destructor, called by those of the event classes.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AParkEvent.h"
#include "TNewDelete.h"

// Not exported: the destructor is the function at 0x602AE0.
AParkEvent::~AParkEvent()
{
    if (m_pParams)
    {
        delete[] m_pParams;
    }
}
