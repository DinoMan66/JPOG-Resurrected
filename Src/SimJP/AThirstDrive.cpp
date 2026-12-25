// AThirstDrive (SimJP.exe): one of a dinosaur's drives.
#include "ADriveClasses.h"
#include "APerception.h"
#include "AActiveUnit.h"

AThirstDrive::AThirstDrive()
{
    m_uiDriveType = 6;
    m_fN = 0.9f;
    m_fA = 0.3f;
}

AThirstDrive::~AThirstDrive()
{
}

float AThirstDrive::Avail(const AActiveUnit& unit)
{
    if (unit.GetPerception())
    {
        return unit.GetPerception()->GetHighestAvailability(static_cast<APerception::AvailabilityType>(2), unit);
    }
    return 0.0f;
}
