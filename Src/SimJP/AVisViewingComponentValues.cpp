// AVisViewingComponent: creation, and the values that the dialog shows.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisViewingComponent.h"
#include "ASteer.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"
#include "PPropertyValue.h"
#include "TMath.h"
#include "TSystem.h"

void AVisViewingComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AVisComponent::Initialise(unit, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fPerceptionRange, "PerceptionRange", properties);
    m_oEnclosureAnalyser.Create(unit, 100.0f, 0.0f);
    m_oEnclosureAnalyser.SetPerceptionRadius(m_fPerceptionRange);
    m_oEnclosureAnalyser.SetOnlyDetectActiveDinos(true);
    int directedPerception = 0;
    if (AUnitFactoryUnitType::GetUnitAttribute(directedPerception, "DirectedPerception", properties) && directedPerception)
    {
        int rotateY = 0;
        AUnitFactoryUnitType::GetUnitAttribute(rotateY, "PerceptionRotateY", properties);
        Toshi::TVector3 direction;
        unit.GetSteer().GetFacingDir(direction);
        direction.RotateY(rotateY * (Toshi::TMath::PI / 180.0f));
        m_oEnclosureAnalyser.SetPerceptionDirection(direction);
    }
}

void AVisViewingComponent::RemoveUserFromList(AUnit& unit)
{
    RemoveUserFromList(FindUserInList(unit));
}

void AVisViewingComponent::GetGUIBuildingStatus(PPropertyValue& value)
{
    AUnitBuilding* building = GetOwnerBuilding();
    int status = 1;
    if (building->IsOverrideFlagSet(static_cast<AUnitBuilding::OverrideStatus>(2)))
    {
        status = 3;
    }
    else if (building->IsOverrideFlagSet(static_cast<AUnitBuilding::OverrideStatus>(1)))
    {
        status = 2;
    }
    value = Toshi::TSystem::GetLocale()->Get(sm_aStatusLabels[status]);
}

void AVisViewingComponent::CanModifyBuildingStatus(bool& visible, bool& enabled)
{
    bool canModify = (GetOwnerBuilding()->GetOverrideFlags() & 6) == 0;
    enabled = canModify;
    visible = canModify;
}

void AVisViewingComponent::ModifyBuildingStatus(const PPropertyValue& value)
{
    if (GetOwnerBuilding()->IsOverrideFlagSet(static_cast<AUnitBuilding::OverrideStatus>(1)))
    {
        GetOwnerBuilding()->ClearOverrideFlag(static_cast<AUnitBuilding::OverrideStatus>(1));
        GetOwnerBuilding()->SetBuildingClosed(false);
    }
    else
    {
        GetOwnerBuilding()->SetOverrideFlag(static_cast<AUnitBuilding::OverrideStatus>(1));
    }
}

void AVisViewingComponent::SetUpgradeBinoculars(const PPropertyValue& value)
{
    m_oEnclosureAnalyser.SetPerceptionRadius(value.GetBoolean() == true ? m_fPerceptionRange * g_8c5324 : m_fPerceptionRange);
}

void AVisViewingComponent::GetEnvironmentExperience(PPropertyValue& value)
{
    value = m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(static_cast<AQualities::QualityTypes>(2));
}

void AVisViewingComponent::GetViolentExperience(PPropertyValue& value)
{
    value = m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(static_cast<AQualities::QualityTypes>(0));
}

void AVisViewingComponent::GetNonviolentExperience(PPropertyValue& value)
{
    value = m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(static_cast<AQualities::QualityTypes>(1));
}

// The dialog changes the duration in steps of a tenth
void AVisViewingComponent::ModifyDuration(const PPropertyValue& value)
{
    if (value.GetInteger() >= 0.0f)
    {
        m_fDuration += 0.1f;
    }
    else
    {
        m_fDuration -= 0.1f;
    }
}

void AVisViewingComponent::CanModifyDuration(bool& canIncrease, bool& canDecrease)
{
    canIncrease = m_fDuration > 0.0f;
    canDecrease = m_fDuration < 1.0f;
}
