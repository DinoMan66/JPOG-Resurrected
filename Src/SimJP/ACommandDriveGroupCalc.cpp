// ACommandDriveGroup (SimJP.exe): the value of its one drive.
#include "ARegisteredClasses.h"

ADriveValue ACommandDriveGroup::CalcDriveGroup()
{
    return m_apDrives[0]->GetDriveValue();
}
