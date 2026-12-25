// APlayDrive: the drive of a unit to play.
#include "APlayDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(APlayDrive)

float APlayDrive::Need(const AActiveUnit& unit)
{
    return 1.0f;
}

APlayDrive::APlayDrive()
{
    m_uiDriveType = 13;
    m_fN = 0.0f;
    m_fA = 1.0f;
}

APlayDrive::~APlayDrive()
{
}
