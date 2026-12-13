// ADrive: saving.
#include "ADrive.h"
#include "ASaveData.h"

bool ADrive::Serialise(ASaveData& data)
{
    data.PutValue("Type", m_uiDriveType);
    data.PutValue("ValueIDX", m_oDriveValue.m_uiIDX);
    data.PutValue("ValueVal", m_oDriveValue.m_fValue);
    data.PutValue("Prev", m_fLastDriveValue);
    return true;
}
