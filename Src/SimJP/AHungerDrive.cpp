// AHungerDrive (SimJP.exe): one of a dinosaur's drives.
#include "ADriveClasses.h"
#include "APerception.h"
#include "AActiveUnit.h"

AHungerDrive::AHungerDrive()
{
    m_uiDriveType = 5;
    m_fN = 0.9f;
    m_fA = 0.05f;
}

AHungerDrive::~AHungerDrive()
{
}

float AHungerDrive::Avail(const AActiveUnit& unit)
{
    if (unit.GetPerception())
    {
        return unit.GetPerception()->GetHighestAvailability(static_cast<APerception::AvailabilityType>(1), unit);
    }
    return 0.0f;
}
