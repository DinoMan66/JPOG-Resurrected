// AStaffController: creation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AStaffController.h"
#include "AUnitFactoryUnitType.h"

void AStaffController::Initialise(AUnit& unit, const PProperties* properties)
{
    AUnitComponent::Initialise(unit, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iMinStaff, "MinStaff", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iMaxStaff, "MaxStaff", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fWagePerStaff, "Wages", properties);
    m_iNumStaff = m_iMinStaff;
    int fireStaffOnDamage = 0;
    AUnitFactoryUnitType::GetUnitAttribute(fireStaffOnDamage, "FireStaffOnDamage", properties);
    if (fireStaffOnDamage)
    {
        m_bFireStaffOnDamage = true;
    }
}
