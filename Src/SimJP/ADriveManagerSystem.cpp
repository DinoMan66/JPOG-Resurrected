// ADriveManager: the drive system of a unit.
#include "AActiveUnit.h"
#include "ADriveClasses.h"
#include "AUnitFood.h"
#include "ASaveData.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TMemory.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

ADriveManager::ADriveManager()
{
    m_ucPrimaryDrive = 0;
    m_pDriveSystem = 0;
    m_fRefreshTime = 1.0f;
    m_fRefreshTime = m_fRefreshTime * g_oTheApp.GetRootTask()->GetRandom().GetFloat();
}

ADriveManager::~ADriveManager()
{
    if (m_pDriveSystem)
    {
        delete m_pDriveSystem;
        m_pDriveSystem = 0;
    }
}

bool ADriveManager::Create(const AActiveUnit& unit)
{
    unit.GetClass();
    if (unit.IsDinosaur() == true)
    {
        m_pDriveSystem = new ADinosaurDriveSystem();
    }
    else if (unit.IsA(AUnitFood::m_sClass) == true)
    {
        m_pDriveSystem = new ADinosaurDriveSystem();
    }
    else if (unit.IsHuman() == true)
    {
        m_pDriveSystem = new AHumanDriveSystem();
    }
    if (!m_pDriveSystem)
    {
        return false;
    }
    m_pDriveSystem->Create(unit);
    return true;
}

bool ADriveManager::Serialise(ASaveData& data)
{
    data.StartSubSection("DriveManager");
    if (m_ucPrimaryDrive == 14 || m_ucPrimaryDrive == 18 || m_ucPrimaryDrive == 19)
    {
        m_ucPrimaryDrive = 1;
    }
    data.PutValue("Drive", m_ucPrimaryDrive);
    data.PutValue("UpdateInterval", m_fRefreshTime);
    m_pDriveSystem->Serialise(data);
    data.EndSubSection("DriveManager");
    return true;
}

bool ADriveManager::Deserialise(ASaveData& data)
{
    data.StartSubSection("DriveManager");
    data.GetValue("Drive", m_ucPrimaryDrive);
    data.GetValue("UpdateInterval", m_fRefreshTime);
    m_pDriveSystem->Deserialise(data);
    data.EndSubSection("DriveManager");
    return true;
}

void ADriveManager::UpdateDrives(const AActiveUnit& unit)
{
    if (m_pDriveSystem)
    {
        m_pDriveSystem->UpdateDrives(unit);
    }
}
