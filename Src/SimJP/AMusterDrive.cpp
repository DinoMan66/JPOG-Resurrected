// AMusterDrive (SimJP.exe)
#include "ADriveClasses.h"
#include "AActiveUnit.h"
#include "ASaveData.h"

float AMusterDrive::Need(const AActiveUnit& unit)
{
    return 1.0f;
}

AMusterDrive::AMusterDrive()
{
    m_uiDriveType = 24;
    m_fN = 0.0f;
    m_fA = 1.0f;
}

AMusterDrive::~AMusterDrive()
{
}

bool AMusterDrive::Deserialise(ASaveData& data)
{
    if (data.GetClassVersionMinor(GetClass()) < 2)
    {
        m_uiDriveType = 24;
        m_oDriveValue.m_uiIDX = 6;
        m_oDriveValue.m_fValue = 0.0f;
        m_fLastDriveValue = 0.0f;
        return true;
    }
    return ADrive::Deserialise(data);
}

float AMusterDrive::Avail(const AActiveUnit& unit)
{
    if (unit.GetPerception() && unit.HasMusterTarget() == true)
    {
        return 1.0f;
    }
    return 0.0f;
}
