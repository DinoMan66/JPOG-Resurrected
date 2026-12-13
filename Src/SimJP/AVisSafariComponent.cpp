// AVisSafariComponent: the safari ride attraction with its jeep.
#include "AVisSafariComponent.h"
#include "AWeatherManager.h"

extern AWeatherManager* g_8500a0;
#include "PPropertyValue.h"
#include "ASafariNetwork.h"
#include "ASafariNetworkManager.h"

extern ASafariNetworkManager* g_85009c;
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AVisSafariComponent)

Toshi::TManagedPtr<AUnitProxy>& AVisSafariComponent::GetRideUnit()
{
    return m_oRideUnit;
}

bool AVisSafariComponent::HasPostCreatedGameState()
{
    return true;
}

AAccessorTable* AVisSafariComponent::GetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(g_8b6d70);
}

AAccessorTable* AVisSafariComponent::StaticGetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(g_8b6d70);
}

AEnclosureAnalyser* AVisSafariComponent::GetEnclosureAnalyser()
{
    return reinterpret_cast<AEnclosureAnalyser*>(m_aEnclosureAnalyser);
}

AVisitorInterface::VisitorDrive AVisSafariComponent::GetPrimaryVisitorDrive() const
{
    return static_cast<AVisitorInterface::VisitorDrive>(3);
}

Toshi::TVector2 AVisSafariComponent::GetSafariEnd()
{
    return m_oSafariStart;
}

Toshi::TVector2 AVisSafariComponent::GetSafariStart()
{
    return m_oSafariStart;
}

AUnitVehicle* AVisSafariComponent::GetJeep()
{
    return reinterpret_cast<AUnitVehicle*>(m_oRideUnit->m_pUnit);
}

bool AVisSafariComponent::IsRideComplete()
{
    return m_iSafariState == 5;
}

bool AVisSafariComponent::NetworkComplete()
{
    return false;
}

void AVisSafariComponent::InitialiseRoadNetwork()
{
}

void AVisSafariComponent::GarageHelp_EnableEntryArrow(bool enable)
{
}

void AVisSafariComponent::CanChangeUserControlledState(bool& visible, bool& enabled)
{
    visible = enabled = true;
}

void AVisSafariComponent::CanModifyPrice(bool& visible, bool& enabled)
{
    visible = m_iSafariState != 3;
}

void AVisSafariComponent::SwitchOffUserControlledState()
{
    m_bUserControlled = false;
}

const AHQualities* AVisSafariComponent::GetDinoHabitatQualities() const
{
    return reinterpret_cast<const AHQualities*>(m_aHabitatQualities);
}

const bool& AVisSafariComponent::IsGarageDoorOpen()
{
    return m_bGarageDoorOpen;
}

void AVisSafariComponent::CanCreatePath(bool& visible, bool& enabled)
{
    visible = m_iSafariState == 0 || !m_bRideRunning;
}

void AVisSafariComponent::CanDeletePath(bool& visible, bool& enabled)
{
    visible = m_iSafariState == 0 || !m_bRideRunning;
}

void AVisSafariComponent::CanJumpToUnit(bool& visible, bool& enabled)
{
    if (m_bRideRunning && m_iSafariState)
    {
        visible = true;
    }
    else
    {
        visible = false;
    }
}

void AVisSafariComponent::GetUserControlledState(PPropertyValue& value)
{
    value = m_bUserControlled;
}

void AVisSafariComponent::ModifyUserControlledState(const PPropertyValue& value)
{
    m_bUserControlled = !m_bUserControlled;
    if (m_bUserControlled == true)
    {
        g_85009c->SwitchUserControlledState(this);
    }
}

void AVisSafariComponent::SetUpgradeUmbrellas(const PPropertyValue& value)
{
    m_bUpgradeUmbrellas = value.GetBoolean();
}

void AVisSafariComponent::DeletePath(const PPropertyValue& value)
{
    m_pNetwork->ResetNetwork();
}

bool AVisSafariComponent::IsPreventedByWeather()
{
    switch (g_8500a0->m_eCurrentWeather)
    {
    case 2:
        if (m_bUpgradeUmbrellas)
            return false;
    case 3:
        return true;
    }
    return false;
}

Toshi::TManagedPtr<AUnitProxy> AVisSafariComponent::GetSafariJeep()
{
    return m_oRideUnit;
}

AVisSafariComponent::SafariState AVisSafariComponent::GetState() const
{
    return (SafariState)m_iSafariState;
}
