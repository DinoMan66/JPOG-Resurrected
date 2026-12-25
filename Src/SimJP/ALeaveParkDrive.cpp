// ALeaveParkDrive: the urge to leave the park.
#include "ALeaveParkDrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ALeaveParkDrive)

float ALeaveParkDrive::Avail(const AActiveUnit& unit)
{
    return 0.0f;
}

float ALeaveParkDrive::Need(const AActiveUnit& unit)
{
    return 0.0f;
}

ALeaveParkDrive::ALeaveParkDrive()
{
    m_uiDriveType = 0;
    m_fN = 0.9f;
    m_fA = 0.05f;
}

ALeaveParkDrive::~ALeaveParkDrive()
{
}
