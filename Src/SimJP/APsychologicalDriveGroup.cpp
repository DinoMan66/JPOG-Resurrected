// APsychologicalDriveGroup: loading; saves before version 2 also hold two drives that no longer exist.
#include "ADriveClasses.h"
#include "ACommunicateDrive.h"
#include "AMateDrive.h"
#include "ASaveData.h"

bool APsychologicalDriveGroup::Deserialise(ASaveData& data)
{
    if (data.GetClassVersionMajor(m_sClass) < 2)
    {
        data.StartSubSection("DriveGroup");
        for (int i = 0; i < m_iNumDrives; i++)
        {
            m_apDrives[i]->Deserialise(data);
        }
        ACommunicateDrive communicateDrive;
        AMateDrive mateDrive;
        communicateDrive.Deserialise(data);
        mateDrive.Deserialise(data);
        data.EndSubSection("DriveGroup");
    }
    else
    {
        ADriveGroup::Deserialise(data);
    }
    return true;
}