// ADriveGroup and ADriveSystem: saving and loading.
#include "ARegisteredClasses.h"
#include "ASaveData.h"

bool ADriveGroup::Serialise(ASaveData& data)
{
    data.StartSubSection("DriveGroup");
    for (int i = 0; i < m_iNumDrives; i++) {
        m_apDrives[i]->Serialise(data);
    }
    data.EndSubSection("DriveGroup");
    return true;
}

bool ADriveGroup::Deserialise(ASaveData& data)
{
    data.StartSubSection("DriveGroup");
    for (int i = 0; i < m_iNumDrives; i++) {
        m_apDrives[i]->Deserialise(data);
    }
    data.EndSubSection("DriveGroup");
    return true;
}

bool ADriveSystem::Serialise(ASaveData& data)
{
    data.StartSubSection("DriveSystem");
    for (int i = 0; i < m_iNumDriveGroups; i++) {
        m_apDriveGroups[i]->Serialise(data);
    }
    data.EndSubSection("DriveSystem");
    return true;
}

bool ADriveSystem::Deserialise(ASaveData& data)
{
    data.StartSubSection("DriveSystem");
    for (int i = 0; i < m_iNumDriveGroups; i++) {
        m_apDriveGroups[i]->Deserialise(data);
    }
    data.EndSubSection("DriveSystem");
    return true;
}
