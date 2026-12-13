// AHurtDrive: the drive of a unit to recover from being hurt.
#include "AActiveUnit.h"
#include "AHurtDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AHurtDrive)

float AHurtDrive::Avail(const AActiveUnit& unit)
{
    return 0.0f;
}

float AHurtDrive::Need(const AActiveUnit& unit)
{
    if (unit.IsHurt())
        return 1.0f;
    return 0.0f;
}

AHurtDrive::AHurtDrive()
{
    m_uiDriveType = 22;
    m_fN = 0.9f;
    m_fA = 0.3f;
}

AHurtDrive::~AHurtDrive()
{
}
