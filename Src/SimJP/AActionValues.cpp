#include "AActionValues.h"

extern AActionValues g_8afc80;

AActionValues& __stdcall AActionValues::GetActionValues()
{
    return g_8afc80;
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

const Toshi::TCString& __stdcall AActionValues::GetName(AActionTypes action)
{
    return ms_aoNames[action];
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
