// AMateDrive: the drive of a unit to mate.
#include "AMateDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AMateDrive)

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
