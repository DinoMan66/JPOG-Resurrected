// AStressDrive: the drive of a unit to calm down.
#include "AStressDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AStressDrive)

float AStressDrive::Avail(const AActiveUnit& unit)
{
    return 1.0f;
}

AStressDrive::AStressDrive()
{
    m_uiDriveType = 16;
    m_fN = 0.9f;
    m_fA = 0.3f;
}

AStressDrive::~AStressDrive()
{
}
