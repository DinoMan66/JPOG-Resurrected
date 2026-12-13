// AScriptMoveManager: dropping every recorded camera transition.
#include "AScriptMoveManager.h"
#include "TNewDelete.h"
#include "ACameraMove.h"

void AScriptMoveManager::ClearTransitions()
{
    for (int i = 0; i < m_iNumTransitions; i++)
    {
        delete m_ppTransitions[i];
        m_ppTransitions[i] = 0;
    }
    if (m_ppTransitions != 0)
        delete[] m_ppTransitions;
    m_ppTransitions = 0;
    m_unk0C = 0;
    m_iNumTransitions = 0;
}
