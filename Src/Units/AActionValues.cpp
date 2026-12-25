// Action and quality tables.
#include "AActionValues.h"

const Toshi::TCString& AActionValues::GetName(AActionTypes action)
{
    return scm_aActions[action];
}

AActionValues& AActionValues::GetActionValues()
{
    return sm_oSingleton;
}

int AActionValues::GetMessageId(AActionTypes action)
{
    return m_aActions[action].m_iMessageId;
}

AActionValues::AActionStyle AActionValues::GetStyle(AActionTypes action)
{
    return m_aActions[action].m_eStyle;
}

float AActionValues::GetValue(AActionTypes action, AQualities::QualityTypes quality)
{
    return m_aActions[action].m_afQualities[quality];
}

float AQualities::GetValue(QualityTypes type) const
{
    return m_afValues[type];
}

float AQualities::GetOONumTypes()
{
    return 1.0f / NUM_QUALITIES;
}

int __stdcall AActionValues::GetID(const char* name)
{
    for (int i = 0; i < NUM_ACTIONS; i++)
    {
        if (scm_aActions[i] == name)
        {
            return i;
        }
    }
    return -1;
}
