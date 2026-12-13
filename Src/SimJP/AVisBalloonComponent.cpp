// AVisBalloonComponent: the balloon ride attraction.
#include "AVisBalloonComponent.h"
#include "TNewDelete.h"
#include "AUnit.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AVisBalloonComponent)

AEnclosureAnalyser* AVisBalloonComponent::GetEnclosureAnalyser()
{
    return reinterpret_cast<AEnclosureAnalyser*>(m_aEnclosureAnalyser);
}

void AVisBalloonComponent::AttachRescuedVisitorToRide(AVisibleUnit* visitor)
{
}

Toshi::TManagedPtr<AUnitProxy>& AVisBalloonComponent::GetRideUnit()
{
    return m_oBalloon;
}

bool AVisBalloonComponent::HasPostCreatedGameState()
{
    return true;
}

AAccessorTable* AVisBalloonComponent::GetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(g_8b6f70);
}

bool AVisBalloonComponent::IsCloseRideWeather() const
{
    if (g_8500a0->m_eCurrentWeather == 2 || g_8500a0->m_eCurrentWeather == 3)
    {
        return true;
    }
    return false;
}

void AVisBalloonComponent::CanPurchaseBalloon(bool& visible, bool& enabled)
{
    visible = m_iBalloonState == 0;
}

void AVisBalloonComponent::CanJumpToUnit(bool& visible, bool& enabled)
{
    visible = m_oBalloon != 0;
}

void AVisBalloonComponent::CanCreatePath(bool& visible, bool& enabled)
{
    visible = m_iBalloonState == 0 || m_iBalloonState == 1;
}

bool AVisBalloonComponent::IsRideComplete()
{
    if (m_unkC0 && m_iBalloonState == 1)
    {
        return true;
    }
    return false;
}

void AVisBalloonComponent::SetTimeUntilCrash(float time)
{
    m_fTimeUntilCrash = time;
}

void AVisBalloonComponent::SetPathComplete()
{
    m_bPathComplete = true;
}

bool AVisBalloonComponent::PostRideComplete()
{
    bool complete = false;
    if (!IsBalloonDoorAnimPlaying())
        complete = true;
    return complete;
}

bool AVisBalloonComponent::PreRideComplete()
{
    bool complete = false;
    if (!IsBalloonDoorAnimPlaying())
        complete = true;
    return complete;
}

bool AVisBalloonComponent::BalloonExists() const
{
    return (m_oBalloon ? m_oBalloon->m_pUnit : 0) != 0;
}
