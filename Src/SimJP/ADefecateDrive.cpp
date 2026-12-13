// ADefecateDrive (SimJP.exe)
#include "ARegisteredClasses.h"

float ADefecateDrive::Avail(const AActiveUnit& unit)
{
    return 1.0f;
}

ADefecateDrive::ADefecateDrive()
{
    m_uiDriveType = 7;
    m_fN = 0.8f;
    m_fA = 0.1f;
}

ADefecateDrive::~ADefecateDrive()
{
}
