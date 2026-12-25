// ADefTerritoryDrive (SimJP.exe): the constructor.
#include "ADriveClasses.h"
#include "AApplication.h"

ADefTerritoryDrive::ADefTerritoryDrive()
{
    m_uiDriveType = 0x17;
    m_fN = 0.9f;
    m_fA = 0.3f;
    m_unk1C = g_oApplication.GetKernel()->GetSystemTimer()->GetCurrent();
}
