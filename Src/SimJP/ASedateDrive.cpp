// ASedateDrive (SimJP.exe)
#include "ARegisteredClasses.h"

float ASedateDrive::Avail(const AActiveUnit& unit)
{
    return 1.0f;
}

ASedateDrive::ASedateDrive()
{
    m_uiDriveType = 4;
    m_fN = 1.0f;
    m_fA = 0.1f;
}

ASedateDrive::~ASedateDrive()
{
}
