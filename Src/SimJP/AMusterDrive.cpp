// AMusterDrive (SimJP.exe)
#include "ARegisteredClasses.h"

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
