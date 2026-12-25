// AAvoidBeaconComponent: the part of a beacon that scares animals away.
#include "AAccessorTable.h"
#include "AUnitBuilding.h"
#include "ABuildingParticles.h"
#include "ABaseAccessor.h"
#include "AAvoidBeaconComponent.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(AAvoidBeaconComponent)

bool AAvoidBeaconComponent::IsDamaged() const
{
    return m_iState == 2;
}

void AAvoidBeaconComponent::SetInstantRecharge(bool instant)
{
    m_bInstantRecharge = instant;
}

const bool& AAvoidBeaconComponent::IsAnimationPlaying()
{
    return m_bAnimationPlaying;
}

void AAvoidBeaconComponent::CanChangeResponseState(bool& visible, bool& enabled)
{
    if (m_iState != 2)
    {
        visible = true;
        enabled = true;
    }
    else
    {
        visible = false;
        enabled = false;
    }
}

bool AAvoidBeaconComponent::IsBeaconState(const AAvoidBeaconComponent::BeaconResponseState& state)
{
    return state == m_iState;
}

void AAvoidBeaconComponent::GetUpkeepPerMonth(PPropertyValue& value)
{
    value = 300;
}

void AAvoidBeaconComponent::GetResponseState(PPropertyValue& value)
{
    if (m_iState != 2)
    {
        value = m_iState;
    }
    else
    {
        value = 0;
    }
}

AAccessorTable* __stdcall AAvoidBeaconComponent::StaticGetAccessorTable()
{
    return &sm_oAccessorTable;
}

AAccessorTable* AAvoidBeaconComponent::GetAccessorTable()
{
    return &sm_oAccessorTable;
}

// The named properties that the dialogs read and change.
void __stdcall AAvoidBeaconComponent::InitialiseStatic()
{
    sm_oAccessorTable.Initialise(0);
    sm_oAccessorTable.AddAccessor("AvoidResponseState",
        static_cast<AAccessor::GetFunction>(&AAvoidBeaconComponent::GetResponseState),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AAvoidBeaconComponent::CanChangeResponseState),
        static_cast<AAccessor::SetFunction>(&AAvoidBeaconComponent::ModifyResponseState));
    sm_oAccessorTable.AddAccessor("BeaconPowerLeft",
        static_cast<AAccessor::GetFunction>(&AAvoidBeaconComponent::GetPowerLeft));
}

AAvoidanceBeconParticles* AAvoidBeaconComponent::FindBeconParticles()
{
    Toshi::TNodeList<ABuildingParticlesNode>& particles = static_cast<AUnitBuilding*>(GetOwner())->GetBuildingParticles();
    for (Toshi::TNodeList<ABuildingParticlesNode>::Iterator it = particles.Begin(); it != Toshi::TNodeList<ABuildingParticlesNode>::Iterator(particles.End()); ++it)
    {
        if (it->m_oParticles.f4e5150() == 4)
        {
            return it->m_oParticles.f4e5170();
        }
    }
    return 0;
}
