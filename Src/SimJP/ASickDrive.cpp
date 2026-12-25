// ASickDrive (SimJP.exe)
#include "ADriveClasses.h"
#include "AActiveUnit.h"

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

float ASickDrive::Need(const AActiveUnit& unit)
{
    if (const_cast<AActiveUnit&>(unit).IsSick() == true)
    {
        return const_cast<AActiveUnit&>(unit).GetVar(8);
    }
    return 0.0f;
}
