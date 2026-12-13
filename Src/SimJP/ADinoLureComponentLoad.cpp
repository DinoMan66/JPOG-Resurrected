// ADinoLureComponent: loading.
#include "ADinoLureComponent.h"
#include "ASaveData.h"
#include "AParkTime.h"

extern AParkTime* g_850054;

bool ADinoLureComponent::Deserialise(ASaveData& data)
{
    data.GetValue("m_iEmitState", m_iEmitState);
    signed char lureType;
    data.GetValue("m_eLureType", lureType);
    m_iGasState = lureType;
    data.GetValue("m_uiLastMonthEmitted", m_uiLastMonthEmitted);
    data.GetValue("m_uiLastEmittedYear", m_uiEmitYear);
    float totalDays = g_850054->GetTotalGameDays();
    data.GetValue("m_bLureIsOn", m_bDispensing, false);
    data.GetValue("m_fDayLastEmitted", m_fDayLastEmitted, totalDays);
    return true;
}
