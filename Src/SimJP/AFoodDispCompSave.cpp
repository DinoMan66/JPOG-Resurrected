// AFoodDispComp: saving and loading.
#include "AFoodDispComp.h"
#include "ASaveData.h"

bool AFoodDispComp::Serialise(ASaveData& data)
{
    data.PutValue("CurrentFoodType", m_iFoodType);
    data.PutValue("Frequency", m_fFrequency);
    data.PutValue("NumberSpawned", m_iNumSpawned);
    data.PutValue("NextReleaseTime", m_fNextReleaseTime);
    data.PutValue("OperationMode", m_iDispenseMode);
    data.PutValue("Flags", m_ucFlags);
    data.PutValue("DelayForNextRelease", m_fDelayForNextRelease);
    data.PutValue("DelayForDoorClosed", m_fDelayForDoorClosed);
    return true;
}

bool AFoodDispComp::Deserialise(ASaveData& data)
{
    unsigned short version = data.GetClassVersionMajor(m_sClass);
    data.GetValue("CurrentFoodType", m_iFoodType);
    data.GetValue("Frequency", m_fFrequency);
    data.GetValue("NumberSpawned", m_iNumSpawned);
    data.GetValue("NextReleaseTime", m_fNextReleaseTime);
    data.GetValue("OperationMode", m_iDispenseMode);
    data.GetValue("Flags", m_ucFlags);
    if (version < 3)
    {
        m_fDelayForNextRelease = 0.0f;
        m_fDelayForDoorClosed = 0.0f;
    }
    else
    {
        data.GetValue("DelayForNextRelease", m_fDelayForNextRelease);
        data.GetValue("DelayForDoorClosed", m_fDelayForDoorClosed);
    }
    if (version < 2)
        m_iNumSpawned = 0;
    return true;
}
