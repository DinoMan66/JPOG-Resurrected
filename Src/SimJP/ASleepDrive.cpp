// ASleepDrive: the drive of a unit to sleep.
#include "ASleepDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASleepDrive)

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
