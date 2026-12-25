// ASleepDrive: the drive of a unit to sleep.
#include "ASleepDrive.h"
#include "TNewDelete.h"
#include "AActiveUnit.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASleepDrive)

float ASleepDrive::Avail(const AActiveUnit& unit)
{
    return 1.0f;
}

ASleepDrive::ASleepDrive()
{
    m_uiDriveType = 8;
    m_fN = 1.0f;
    m_fA = 0.1f;
}

ASleepDrive::~ASleepDrive()
{
}

float ASleepDrive::Need(const AActiveUnit& unit)
{
    return unit.GetVar(3);
}
