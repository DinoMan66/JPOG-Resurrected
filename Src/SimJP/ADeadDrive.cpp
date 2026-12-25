// ADeadDrive: the drive of a unit to stay dead.
#include "ADeadDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADeadDrive)

float ADeadDrive::Need(const AActiveUnit& unit)
{
    return 2.0f;
}

ADeadDrive::ADeadDrive()
{
    m_uiDriveType = 2;
    m_fN = 0.0f;
    m_fA = 1.0f;
}

ADeadDrive::~ADeadDrive()
{
}
