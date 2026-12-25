// ADirectiveDrive: the urge to follow a directive.
#include "ADirectiveDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADirectiveDrive)

float ADirectiveDrive::Avail(const AActiveUnit& unit)
{
    return 0.0f;
}

float ADirectiveDrive::Need(const AActiveUnit& unit)
{
    return 0.0f;
}

ADirectiveDrive::ADirectiveDrive()
{
    m_uiDriveType = 18;
    m_fN = 0.9f;
    m_fA = 0.3f;
}

ADirectiveDrive::~ADirectiveDrive()
{
}
