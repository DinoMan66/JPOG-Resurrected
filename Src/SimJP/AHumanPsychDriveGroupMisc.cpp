// AHumanPsychDriveGroup: small functions.
#include "ADriveClasses.h"
#include "ADrive.h"

ADriveValue AHumanPsychDriveGroup::CalcDriveGroup()
{
    ADriveValue first = Hysteresis(*m_apDrives[0], 0.3f, 1.0f);
    ADriveValue second = Hysteresis(*m_apDrives[1], 0.3f, 0.6f);
    ADriveValue third = Hysteresis(*m_apDrives[2], 0.3f, 0.7f);
    const ADriveValue result = Threshold(Max(3, first, second, third), 0.2f);
    return result;
}
