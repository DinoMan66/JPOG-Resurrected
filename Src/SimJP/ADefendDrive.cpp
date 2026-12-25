// ADefendDrive: the urge to defend.
#include "ADefendDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADefendDrive)

float ADefendDrive::Avail(const AActiveUnit& unit)
{
    return 0.0f;
}

float ADefendDrive::Need(const AActiveUnit& unit)
{
    return 0.0f;
}

ADefendDrive::ADefendDrive()
{
    m_uiDriveType = 12;
    m_fN = 0.0f;
    m_fA = 1.0f;
}

ADefendDrive::~ADefendDrive()
{
}
