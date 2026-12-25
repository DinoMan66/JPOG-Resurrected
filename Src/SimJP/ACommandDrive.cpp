// ACommandDrive: the drive of a unit to obey a command.
#include "AActiveUnit.h"
#include "ACommandDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ACommandDrive)

float ACommandDrive::Avail(const AActiveUnit& unit)
{
    return 0.0f;
}

float ACommandDrive::Need(const AActiveUnit& unit)
{
    if (unit.m_oDirectives.IsEmpty())
        return 0.0f;
    return 1.0f;
}

ACommandDrive::ACommandDrive()
{
    m_uiDriveType = 19;
    m_fN = 0.9f;
    m_fA = 0.3f;
}

ACommandDrive::~ACommandDrive()
{
}
