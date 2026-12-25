// AFleeDrive: the drive of a unit to flee.
#include "AFleeDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFleeDrive)

float AFleeDrive::Need(const AActiveUnit& unit)
{
    return 1.0f;
}

AFleeDrive::AFleeDrive()
{
    m_uiDriveType = 11;
    m_fN = 0.0f;
    m_fA = 1.0f;
}

AFleeDrive::~AFleeDrive()
{
}
