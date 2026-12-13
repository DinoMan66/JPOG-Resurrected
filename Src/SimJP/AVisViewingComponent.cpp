// AVisViewingComponent: the part of a viewing platform that visitors watch from.
#include "AVisViewingComponent.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AVisViewingComponent)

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
