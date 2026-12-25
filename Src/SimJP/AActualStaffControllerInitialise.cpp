// AActualStaffController: creation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AActualStaffController.h"
#include "AUnitManager.h"
#include "ASaveData.h"
#include "AActualStaffControllerList.h"
#include "AParkManager.h"
#include "AUnitFactoryUnitType.h"
#include "TNewDelete.h"

void AActualStaffController::Initialise(AUnit& unit, const PProperties* properties)
{
    AStaffController::Initialise(unit, properties);
    int type = 0;
    AUnitFactoryUnitType::GetUnitAttribute(type, "ControllerType", properties);
    m_pList = AParkManager::GetParkManager()->GetStaffControllerList(type);
    m_iStaffType = m_pList->AddController(this);
    int maxStaff = m_iMaxStaff;
    m_aoStaff = new Toshi::TManagedPtr<AUnitProxy>[maxStaff];
    for (int i = 0; i < maxStaff; i++)
    {
        m_aoStaff[i] = 0;
    }
}

bool AActualStaffController::Deserialise(ASaveData& data)
{
    int oldMaxStaff = m_iMaxStaff;
    AStaffController::Deserialise(data);
    int staffSlots;
    data.GetValue("NumStaff", staffSlots);
    int maxStaff = m_iMaxStaff;
    if (oldMaxStaff != maxStaff)
    {
        delete[] m_aoStaff;
        m_aoStaff = new Toshi::TManagedPtr<AUnitProxy>[maxStaff];
        for (int i = 0; i < maxStaff; i++)
        {
            m_aoStaff[i] = 0;
        }
    }
    AUnitManager::GetUnitManager()->DeserialiseUnitProxyArray(data, m_aoStaff, staffSlots);
    m_unk50 = 0;
    int numStaff = m_iNumStaff;
    for (int i = 0; i < numStaff; i++)
    {
        m_pList->StaffAdded();
    }
    return true;
}
