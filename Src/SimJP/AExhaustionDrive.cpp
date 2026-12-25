// AExhaustionDrive: the drive of a unit to rest when exhausted.
#include "AExhaustionDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AExhaustionDrive)

float AExhaustionDrive::Avail(const AActiveUnit& unit)
{
    return 1.0f;
}

AExhaustionDrive::AExhaustionDrive()
{
    m_uiDriveType = 9;
    m_fN = 0.95f;
    m_fA = 0.01f;
}

AExhaustionDrive::~AExhaustionDrive()
{
}
