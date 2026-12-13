// ALureDrive: the drive of a unit to follow a lure.
#include "ALureDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ALureDrive)

float ALureDrive::Avail(const AActiveUnit& unit)
{
    return m_fAvail;
}
