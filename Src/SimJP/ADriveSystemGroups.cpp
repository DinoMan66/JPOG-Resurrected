// ADriveSystem: destruction and the update of the drive groups.
#include "ADriveClasses.h"
#include "TNewDelete.h"

ADriveSystem::~ADriveSystem()
{
    if (m_apDriveGroups)
    {
        for (int i = 0; i < m_iNumDriveGroups; i++)
        {
            delete m_apDriveGroups[i];
        }
        delete[] m_apDriveGroups;
    }
}

void ADriveSystem::UpdateDrives(const AActiveUnit& unit)
{
    for (int i = 0; i < m_iNumDriveGroups; i++)
    {
        m_apDriveGroups[i]->UpdateDrives(unit);
    }
}

unsigned char ADriveSystem::CalcPrimaryDrive()
{
    for (int i = 0; i < m_iNumDriveGroups; i++)
    {
        ADriveValue drive = m_apDriveGroups[i]->Result();
        unsigned char type = drive.m_uiIDX;
        float value = drive.m_fValue;
        if (Subsume(value) == true)
        {
            return type;
        }
    }
    return 1;
}
