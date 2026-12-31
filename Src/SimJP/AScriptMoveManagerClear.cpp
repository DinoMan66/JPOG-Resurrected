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

bool AScriptMoveManager::Deserialise(ASaveData& data)
{
    ClearTransitions();
    data.StartSubSection("PtrArray");
    int count = 0;
    data.GetValue("ArrayLength", count);
    for (int i = 0; i < count; i++)
    {
        ACameraMove::Transition* transition = 0;
        bool isNull;
        data.GetValue("IsNull", isNull);
        if (!isNull)
        {
            Toshi::TCString className;
            data.GetValue("ClassName", className);
            transition = static_cast<ACameraMove::Transition*>(
                Toshi::TClass::Find(className.GetString(0), &ACameraMove::Transition::m_sClass)->CreateObject());
            data.f512720(transition);
        }
        m_oTransitions.Add(transition);
    }
    data.EndSubSection("PtrArray");
    return true;
}
