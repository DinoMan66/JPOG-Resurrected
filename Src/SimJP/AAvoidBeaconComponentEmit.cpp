// AAvoidBeaconComponent: switching the beacon on and off.
#include "AAvoidBeaconComponent.h"
#include "AAnimatableObject.h"
#include "AActiveUnit.h"
#include "AParticles.h"
#include "AUnitManager.h"
#include "PPropertyValue.h"

AAvoidBeaconComponent::AAvoidBeaconComponent()
    : AUnitComponent(true), m_bInstantRecharge(false), m_iState(1), m_iEmitState(0), m_fAvoidCheckTime(0.0f), m_fTimer(0.0f),
      m_bAnimationPlaying(false), m_unk48(7.0f)
{
}

void AAvoidBeaconComponent::ModifyResponseState(const PPropertyValue& value)
{
    value.GetInteger();
    if (m_iState != 1)
    {
        RefreshUnitCache();
        m_iState = 1;
        if (IsEmitState(static_cast<BeaconEmitState>(0)) == true && IsDinosInRange() == true)
        {
            m_iEmitState = 1;
            m_fTimer = GetPowerLevel(static_cast<BeaconEmitState>(0), m_fTimer);
        }
    }
    else
    {
        m_iState = 0;
        if (m_iEmitState == 1)
        {
            StopEmitAnimation();
            m_iEmitState = 0;
            m_fTimer = GetPowerLevel(static_cast<BeaconEmitState>(1), m_fTimer);
        }
    }
}

void AAvoidBeaconComponent::PlayEmitAnimation()
{
    if (m_iState == 0)
    {
        return;
    }
    static_cast<AVisibleUnit*>(m_pOwner->m_pUnit)->GetAnimatableObject()->PlayAnim(static_cast<OBJECT_ANIM_STATES>(0x1F), sm_sAnimationName, true, false);
    m_bAnimationPlaying = true;
    AAvoidanceBeconParticles* particles = FindBeconParticles();
    if (particles)
    {
        particles->vf18();
    }
}

void AAvoidBeaconComponent::StopEmitAnimation()
{
    static_cast<AVisibleUnit*>(m_pOwner->m_pUnit)->GetAnimatableObject()->StopAnimExplicit(static_cast<OBJECT_ANIM_STATES>(0x1F), sm_sAnimationName);
    m_bAnimationPlaying = false;
    AAvoidanceBeconParticles* particles = FindBeconParticles();
    if (particles)
    {
        particles->vf17();
    }
}

bool AAvoidBeaconComponent::IsDinosInRange()
{
    return !m_oUnitsInRange.IsEmpty();
}

void AAvoidBeaconComponent::SetDamageLevel(float health)
{
    if (health >= 0.4f)
    {
        if (m_iState == 2)
        {
            m_iState = 0;
        }
    }
    else
    {
        m_iState = 2;
        StopEmitAnimation();
    }
}
