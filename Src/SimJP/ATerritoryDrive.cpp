// ATerritoryDrive (SimJP.exe)
#include "ARegisteredClasses.h"

float ATerritoryDrive::Need(const AActiveUnit& unit)
{
    return 1.0f;
}

ATerritoryDrive::ATerritoryDrive()
{
    m_uiDriveType = 10;
    m_fN = 0.0f;
    m_fA = 1.0f;
}

ATerritoryDrive::~ATerritoryDrive()
{
}
