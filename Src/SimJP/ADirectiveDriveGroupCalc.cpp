// ADirectiveDriveGroup (SimJP.exe): the value of its one drive.
#include "ADriveClasses.h"

ADriveValue ADirectiveDriveGroup::CalcDriveGroup()
{
    return m_apDrives[0]->GetDriveValue();
}
