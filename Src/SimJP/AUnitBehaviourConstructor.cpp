// AUnitBehaviour: construction.
#include "AUnitBehaviour.h"
#include "TNewDelete.h"

AUnitBehaviour::AUnitBehaviour()
    : m_uiBehaviour(0),
      m_uiPrevBehaviour(0),
      m_pFSM(0),
      m_usFlags(0)
{
    for (int i = 0; i < MAX_CALLS; i++)
    {
        m_oFreeCalls.InsertTail(&m_aCalls[i]);
    }
    m_pLookState = 0;
}
