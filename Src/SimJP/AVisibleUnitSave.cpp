// AVisibleUnit: saving and loading.
#include "AActiveUnit.h"
#include "ASaveData.h"

bool AVisibleUnit::Serialise(ASaveData& data)
{
    AUnit::Serialise(data);
    data.PutValue("AutoSerialiseComponents", m_bAutoSerialiseComponents);
    if (m_bAutoSerialiseComponents)
        SerialiseComponents(data);
    return true;
}

bool AVisibleUnit::Deserialise(ASaveData& data)
{
    AUnit::Deserialise(data);
    bool autoSerialiseComponents;
    data.GetValue("AutoSerialiseComponents", autoSerialiseComponents);
    if (m_bAutoSerialiseComponents)
        DeserialiseComponents(data);
    return true;
}
