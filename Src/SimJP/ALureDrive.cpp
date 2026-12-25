// ALureDrive: the drive of a unit to follow a lure.
#include "ALureDrive.h"
#include "APerception.h"
#include "AActiveUnit.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ALureDrive)

ALureDrive::ALureDrive()
{
    m_fAvail = 0.0f;
    m_uiDriveType = 0x15;
    m_fN = 0.0f;
    m_fA = 0.2f;
}

float ALureDrive::Avail(const AActiveUnit& unit)
{
    return m_fAvail;
}

float ALureDrive::Need(const AActiveUnit& unit)
{
    if (unit.GetPerception())
    {
        m_fAvail = unit.GetPerception()->GetHighestAvailability(static_cast<APerception::AvailabilityType>(10), unit);
        return m_fAvail;
    }
    return 0.0f;
}
