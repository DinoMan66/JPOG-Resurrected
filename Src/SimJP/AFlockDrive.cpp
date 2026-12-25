// AFlockDrive: the drive of a unit to stay with the flock.
#include "AFlockDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFlockDrive)

float AFlockDrive::Avail(const AActiveUnit& unit)
{
    return 0.0f;
}

AFlockDrive::AFlockDrive()
{
    m_uiDriveType = 1;
    m_fN = 0.9f;
    m_fA = 0.3f;
}

AFlockDrive::~AFlockDrive()
{
}
