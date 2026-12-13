// AQualities: saving and loading.
#include "AActionValues.h"
#include "ASaveData.h"

bool AQualities::Deserialise(ASaveData& data)
{
    data.GetValue("QualitiesValues", m_afValues, NUM_QUALITIES);
    data.GetValue("QualitiesDinoSeen", m_uiDinoSeenMask);
    return true;
}

bool AQualities::Serialise(ASaveData& data)
{
    data.PutValue("QualitiesValues", m_afValues, NUM_QUALITIES);
    data.PutValue("QualitiesDinoSeen", m_uiDinoSeenMask);
    return true;
}
