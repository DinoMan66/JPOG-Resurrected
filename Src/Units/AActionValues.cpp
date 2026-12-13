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

float AQualities::GetValueCapped(int type) const
{
    return Toshi::TMath::Min(GetValue(static_cast<QualityTypes>(type)), 1.0f);
}

float AQualities::GetValueCapped(QualityTypes type) const
{
    return Toshi::TMath::Min(GetValue(type), 1.0f);
}
