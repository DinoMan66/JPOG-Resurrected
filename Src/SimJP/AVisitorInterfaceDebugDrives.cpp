// AVisitorInterface: the debug order that raises the drives.
#include "AVisitorInterface.h"

bool AVisitorInterface::ExecuteOrder_DebugIncreaseDrives()
{
    m_afDrive[1] = 0.9f;
    UpdateStateThoughtIcon(static_cast<AVisitorData::VisitorThoughts>(0));
    m_afDrive[2] = 0.9f;
    UpdateStateThoughtIcon(static_cast<AVisitorData::VisitorThoughts>(0));
    m_afDrive[0] = 0.9f;
    UpdateStateThoughtIcon(static_cast<AVisitorData::VisitorThoughts>(0));
    return true;
}
