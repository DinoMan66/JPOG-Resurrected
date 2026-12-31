#include "ADriveClasses.h"
#include "ADrive.h"

ADriveValue ASelfPreservationDriveGroup::CalcDriveGroup()
{
    ADriveValue first = m_apDrives[0]->GetDriveValue();
    ADriveValue second = m_apDrives[1]->GetDriveValue();
    ADriveValue third = m_apDrives[6]->GetDriveValue();
    ADriveValue fourth = m_apDrives[3]->GetDriveValue();
    ADriveValue fifth = m_apDrives[4]->GetDriveValue();
    ADriveValue sixth = Threshold(Hysteresis(*m_apDrives[2], 0.3f, 0.98f), 0.98f);
    ADriveValue seventh = m_apDrives[5]->GetDriveValue();
    ADriveValue highest;
    highest = Max(7, first, second, third, fourth, fifth, sixth, seventh);
    ADriveValue result = Threshold(highest, 0.5f * m_apDrives[highest.m_uiIDX]->m_fA);
    return result;
}
