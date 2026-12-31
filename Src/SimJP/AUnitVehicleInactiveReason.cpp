// AUnitVehicle: why a vehicle stands still. In a file of its own: BreakDown calls SetInactiveReason out of line.
#include "AApplication.h"
#include "AParkEventSystem.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "ASafariSteer.h"
#include "ASoundManager.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitVehicle.h"
#include "PPropertyValue.h"

extern AApplication g_oTheApp;

void AUnitVehicle::SetInactiveReason(InactiveReason reason)
{
    switch (reason)
    {
    case 1:
        if (m_iInactiveReason != 1)
        {
            PPropertyValue vehicleName(m_pTypeInfo->GetScreenName());
            Toshi::TManagedPtr<AUnitProxy> proxy = m_oProxy;
            AParkManager::GetParkEventSystem()->AddUnitEvent(0x1F, proxy, vehicleName);
            m_ucVehicleFlags |= 0x10;
            m_fHealth = 0.0f;
            // A vehicle that the player drives stops with a sound
            if (static_cast<ASafariSteer*>(m_pSteer)->IsSteerState(6) == true && static_cast<ASafariSteer*>(m_pSteer)->IsFlagSet(static_cast<ASafariSteer::JeepFlags>(0x20)) == true)
            {
                g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x26F);
            }
        }
        break;
    case 0:
        break;
    case INACTIVE_REASON_BROKEN_DOWN:
        if (m_iInactiveReason != INACTIVE_REASON_BROKEN_DOWN)
        {
            PPropertyValue vehicleName(m_pTypeInfo->GetScreenName());
            Toshi::TManagedPtr<AUnitProxy> proxy = m_oProxy;
            PPropertyValue depotName(GetDepot()->GetTypeInfo()->GetScreenName());
            PPropertyValue depotNumber(GetDepot()->GetUnitCountIdentifier());
            AParkManager::GetParkEventSystem()->AddUnitEvent(0x24, proxy, depotName, depotNumber);
        }
        break;
    }
    m_iInactiveReason = reason;
}
