// AVisSafariComponent: creation, and the purchase of a new jeep.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisSafariComponent.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ASafariNetworkManager.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitVehicle.h"

void AVisSafariComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AVisRideComponent::Initialise(unit, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iFrontDoorAnimation, "FrontDoorAnim", properties);
    if (m_pNetwork == 0)
    {
        m_pNetwork = AParkManager::GetSafariNetworkManager()->CreateNetwork();
    }
    AParkManager::GetSafariNetworkManager()->AddSafariComponentReference(this);
}
