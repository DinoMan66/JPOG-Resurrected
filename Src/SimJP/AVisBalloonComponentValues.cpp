// AVisBalloonComponent: creation, and the values that the dialogs show.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisBalloonComponent.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "PPropertyValue.h"
#include "TMath.h"
#include "TSystem.h"

void AVisBalloonComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AVisRideComponent::Initialise(unit, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iRideDoorAnimation, "RideOpenDoor", properties);
}

Toshi::TLString AVisBalloonComponent::GetUnitName()
{
    AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitFactory()->GetUnitType(Toshi::TSystem::GetCStringPool()->Get("balloon"));
    return type->GetScreenName();
}

void AVisBalloonComponent::GetEnvironmentExperience(PPropertyValue& value)
{
    value = m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(static_cast<AQualities::QualityTypes>(2));
}

void AVisBalloonComponent::GetViolentExperience(PPropertyValue& value)
{
    value = m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(static_cast<AQualities::QualityTypes>(0));
}

void AVisBalloonComponent::GetNonviolentExperience(PPropertyValue& value)
{
    value = m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(static_cast<AQualities::QualityTypes>(1));
}
