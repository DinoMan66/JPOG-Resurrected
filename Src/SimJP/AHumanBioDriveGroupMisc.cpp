// AHumanBioDriveGroup: small functions.
#include "ADriveClasses.h"
#include "ADrive.h"

ADriveValue AHumanBioDriveGroup::CalcDriveGroup()
{
    ADriveValue first = Hysteresis(*m_apDrives[0], 0.3f, 1.0f);
    ADriveValue second = Hysteresis(*m_apDrives[1], 0.3f, 0.6f);
    ADriveValue third = Hysteresis(*m_apDrives[2], 0.3f, 0.7f);
    ADriveValue fourth = Hysteresis(*m_apDrives[3], 0.4f, 0.6f);
    ADriveValue fifth = m_apDrives[4]->m_oDriveValue;
    const ADriveValue result = Threshold(Max(5, first, second, third, fourth, fifth), 0.2f);
    return result;
}
