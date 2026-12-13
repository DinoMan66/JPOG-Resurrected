// ASickDrive (SimJP.exe)
#include "ARegisteredClasses.h"

float ASickDrive::Avail(const AActiveUnit& unit)
{
    return 1.0f;
}

ASickDrive::ASickDrive()
{
    m_uiDriveType = 17;
    m_fN = 0.9f;
    m_fA = 0.1f;
}

ASickDrive::~ASickDrive()
{
}
