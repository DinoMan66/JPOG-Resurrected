// AScriptMoveManager: dropping every recorded camera transition.
#include "AScriptMoveManager.h"
#include "ASaveData.h"
#include "TNewDelete.h"
#include "ACameraMove.h"

void AScriptMoveManager::ClearTransitions()
{
    for (int i = 0; i < m_oTransitions.m_count; i++)
    {
        delete m_oTransitions.m_data[i];
        m_oTransitions.m_data[i] = 0;
    }
    if (m_oTransitions.m_data != 0)
        delete[] m_oTransitions.m_data;
    m_oTransitions.m_data = 0;
    m_oTransitions.m_capacity = 0;
    m_oTransitions.m_count = 0;
}

bool AScriptMoveManager::Serialise(ASaveData& data)
{
    if (!data.f512840(m_oTransitions))
    {
        return false;
    }
    return true;
}
