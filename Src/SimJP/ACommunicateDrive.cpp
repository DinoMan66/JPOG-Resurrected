// ACommunicateDrive: the drive of a unit to communicate.
#include "ACommunicateDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ACommunicateDrive)

float ACommunicateDrive::Need(const AActiveUnit& unit)
{
    return 0.0f;
}

ACommunicateDrive::ACommunicateDrive()
{
    m_uiDriveType = 14;
    m_fN = 0.9f;
    m_fA = 0.1f;
}

ACommunicateDrive::~ACommunicateDrive()
{
}
