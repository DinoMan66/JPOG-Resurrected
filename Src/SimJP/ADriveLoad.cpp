// ADrive: loading.
#include "ADrive.h"
#include "ASaveData.h"

bool ADrive::Deserialise(ASaveData& data)
{
    data.GetValue("Type", m_uiDriveType);
    data.GetValue("ValueIDX", m_oDriveValue.m_uiIDX);
    data.GetValue("ValueVal", m_oDriveValue.m_fValue);
    data.GetValue("Prev", m_fLastDriveValue);
    return true;
}
