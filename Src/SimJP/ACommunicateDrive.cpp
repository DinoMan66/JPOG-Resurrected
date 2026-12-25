// ACommunicateDrive: the drive of a unit to communicate.
#include "ACommunicateDrive.h"
#include "APerception.h"
#include "AActiveUnit.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ACommunicateDrive)

float ACommunicateDrive::Need(const AActiveUnit& unit)
{
    return 0.0f;
}

ACommunicateDrive::ACommunicateDrive()
{
    m_uiDriveType = 14;
    m_fN = 0.9f;
    m_fA = 0.1f;
}

ACommunicateDrive::~ACommunicateDrive()
{
}

float ACommunicateDrive::Avail(const AActiveUnit& unit)
{
    if (unit.GetPerception())
    {
        return unit.GetPerception()->GetHighestAvailability(static_cast<APerception::AvailabilityType>(0), unit);
    }
    return 0.0f;
}
