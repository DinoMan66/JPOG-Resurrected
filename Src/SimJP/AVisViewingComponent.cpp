// AVisViewingComponent: the part of a viewing platform that visitors watch from.
#define TOSHI_STRING_ASSIGN_NOT_INLINED   // MATCHING_NOTES #21
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AVisComponent.h"
#include "AVisViewingComponent.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "ASaveData.h"
#include "AUnitManager.h"

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(AVisViewingComponent)

const AHQualities* AVisViewingComponent::GetDinoHabitatQualities() const
{
    return &m_oEnclosureAnalyser.GetCurrentQualities();
}

AEnclosureAnalyser* AVisViewingComponent::GetEnclosureAnalyser()
{
    return &m_oEnclosureAnalyser;
}

AVisitorInterface::VisitorDrive AVisViewingComponent::GetPrimaryVisitorDrive() const
{
    return static_cast<AVisitorInterface::VisitorDrive>(3);
}

void AVisViewingComponent::GetLastDinoEvent(PPropertyValue& value)
{
    value = m_oEnclosureAnalyser.GetLastDinosaurEvent();
}

void AVisViewingComponent::GetDuration(PPropertyValue& value)
{
    value = m_fDuration;
}

void AVisViewingComponent::SetDuration(const PPropertyValue& value)
{
    m_fDuration = value.GetFloat();
}

AAccessorTable* __stdcall AVisViewingComponent::StaticGetAccessorTable()
{
    return &sm_oAccessorTable;
}

AAccessorTable* AVisViewingComponent::GetAccessorTable()
{
    return &sm_oAccessorTable;
}

bool AVisViewingComponent::Serialise(ASaveData& data)
{
    AVisComponent::Serialise(data);
    data.PutValue("VisitorDuration", m_fDuration);
    data.f4f78b0(m_oEnclosureAnalyser);
    data.PutValue("UnitsInAnalyser", m_iNumUsers);
    AUnitManager::GetUnitManager()->SerialiseUnitProxyArray(data, m_aoUsers, m_iNumUsers);
    return true;
}

bool AVisViewingComponent::Deserialise(ASaveData& data)
{
    AVisComponent::Deserialise(data);
    data.GetValue("VisitorDuration", m_fDuration);
    data.f4f7820(m_oEnclosureAnalyser);
    data.GetValue("UnitsInAnalyser", m_iNumUsers);
    AUnitManager::GetUnitManager()->DeserialiseUnitProxyArray(data, m_aoUsers, m_iNumUsers);
    return true;
}

// The named properties that the dialogs read and change.
void __stdcall AVisViewingComponent::InitialiseStatic()
{
    sm_oAccessorTable.Initialise(&g_8b6f10);
    sm_oAccessorTable.AddAccessor("Duration",
        static_cast<AAccessor::GetFunction>(&AVisViewingComponent::GetDuration),
        static_cast<AAccessor::SetFunction>(&AVisViewingComponent::SetDuration),
        static_cast<AAccessor::CanModifyFunction>(&AVisViewingComponent::CanModifyDuration),
        static_cast<AAccessor::SetFunction>(&AVisViewingComponent::ModifyDuration));
    sm_oAccessorTable.AddAccessor("ViolentExperience",
        static_cast<AAccessor::GetFunction>(&AVisViewingComponent::GetViolentExperience));
    sm_oAccessorTable.AddAccessor("NonviolentExperience",
        static_cast<AAccessor::GetFunction>(&AVisViewingComponent::GetNonviolentExperience));
    sm_oAccessorTable.AddAccessor("EnvironmentExperience",
        static_cast<AAccessor::GetFunction>(&AVisViewingComponent::GetEnvironmentExperience));
    sm_oAccessorTable.AddAccessor("ExperienceScore",
        static_cast<AAccessor::GetFunction>(&AVisViewingComponent::GetExperienceScore));
    sm_oAccessorTable.AddAccessor("LastDinoEvent",
        static_cast<AAccessor::GetFunction>(&AVisViewingComponent::GetLastDinoEvent));
    sm_oAccessorTable.AddAccessor(new AUpgradeAccessor("ViewPlatBinoculars",
        static_cast<AAccessor::SetFunction>(&AVisViewingComponent::SetUpgradeBinoculars)));
    sm_oAccessorTable.AddAccessor("Status",
        static_cast<AAccessor::GetFunction>(&AVisViewingComponent::GetGUIBuildingStatus),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisViewingComponent::CanModifyBuildingStatus),
        static_cast<AAccessor::SetFunction>(&AVisViewingComponent::ModifyBuildingStatus));
}
