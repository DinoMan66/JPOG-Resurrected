// AAvoidBeaconComponent: the part of a beacon that scares animals away.
#include "AAvoidBeaconComponent.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAvoidBeaconComponent)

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

bool AAvoidBeaconComponent::IsEmitState(const AAvoidBeaconComponent::BeaconEmitState& state)
{
    return state == m_iEmitState;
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
