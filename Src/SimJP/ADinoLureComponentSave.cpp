// ADinoLureComponent: saving.
#include "ADinoLureComponent.h"
#include "ASaveData.h"

bool ADinoLureComponent::Serialise(ASaveData& data)
{
    data.PutValue("m_iEmitState", m_iEmitState);
    signed char lureType = m_iGasState;
    data.PutValue("m_eLureType", lureType);
    data.PutValue("m_uiLastMonthEmitted", m_uiLastMonthEmitted);
    data.PutValue("m_uiLastEmittedYear", m_uiEmitYear);
    data.PutValue("m_bLureIsOn", m_bDispensing);
    data.PutValue("m_fDayLastEmitted", m_fDayLastEmitted);
    return true;
}
