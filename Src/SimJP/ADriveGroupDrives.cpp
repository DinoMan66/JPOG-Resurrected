// ADriveGroup: destruction and the update of the drives.
#include "ADriveClasses.h"
#include "ADrive.h"
#include "TNewDelete.h"

ADriveGroup::~ADriveGroup()
{
    if (m_apDrives)
    {
        for (int i = 0; i < m_iNumDrives; i++)
        {
            delete m_apDrives[i];
        }
        delete[] m_apDrives;
    }
}

void ADriveGroup::UpdateDrives(const AActiveUnit& unit)
{
    for (int i = 0; i < m_iNumDrives; i++)
    {
        m_apDrives[i]->Update(unit);
    }
}

ADriveValue ADriveGroup::Result()
{
    ADriveValue drive = CalcDriveGroup();
    ADriveValue result;
    result.m_fValue = drive.m_fValue;
    result.m_uiIDX = m_apDrives[drive.m_uiIDX]->GetDriveType();
    return result;
}

ADriveValue APsychologicalDriveGroup::CalcDriveGroup()
{
    ADriveValue first = m_apDrives[0]->GetDriveValue();
    ADriveValue second = m_apDrives[1]->GetDriveValue();
    ADriveValue highest;
    highest = Max(2, first, second);
    return highest;
}
