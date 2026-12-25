// AHatcheryComponent: creation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AHatcheryComponent.h"
#include "AUnitFactoryUnitType.h"

void AHatcheryComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AUnitComponent::Initialise(unit, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iCarnAuxPlayItem, "CarnAuxPlayItem", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iHerbAuxPlayItem, "HerbAuxPlayItem", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fAuxPlayTimePeriod, "AuxPlayTimePeriod", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iTopGrateAnimation, "TopGrateAnim", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iMainDoorAnimation, "MainDoorAnim", properties);
    m_iCurrentDinoType = GetNextDinoType(-1);
}
