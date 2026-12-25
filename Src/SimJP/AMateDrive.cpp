// AMateDrive: the drive of a unit to mate.
#include "AMateDrive.h"
#include "APerception.h"
#include "AActiveUnit.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AMateDrive)

float AMateDrive::Need(const AActiveUnit& unit)
{
    return 0.0f;
}

AMateDrive::AMateDrive()
{
    m_uiDriveType = 15;
    m_fN = 0.9f;
    m_fA = 0.3f;
}

AMateDrive::~AMateDrive()
{
}

float AMateDrive::Avail(const AActiveUnit& unit)
{
    if (unit.GetPerception())
    {
        return unit.GetPerception()->GetHighestAvailability(static_cast<APerception::AvailabilityType>(3), unit);
    }
    return 0.0f;
}
