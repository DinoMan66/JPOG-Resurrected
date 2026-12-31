// AMiniSafariState: picks up the visitors around the standing jeep.
#include "AMiniSafariState.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "ASteer.h"
#include "AUnitManager.h"
#include "AUnitVehicle.h"
#include "AVisitorInterface.h"
#include "AVisRideComponent.h"

extern AApplication g_oTheApp;

void AMiniSafariState::ProcessRescueCommand()
{
    if (!IsJeepStationary())
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0xB);
        return;
    }
    unsigned int count;
    AUnitManager* unitManager = AUnitManager::GetUnitManager();
    AVisRideComponent* ride = static_cast<AVisRideComponent*>(static_cast<AVisibleUnit*>(GetVehicle()->GetDepot())->GetComponent(AVisRideComponent::m_sClass));
    int maxOnRide = ride->GetMaxVisitorsOnRideCount();
    if (ride->GetTotalVisitorsInRideCount() < maxOnRide)
    {
        AProxUnit* units = unitManager->VicinityHashCompare(GetVehicle()->GetSteer().GetPosition(), sm_fVisitorsRescueRange, count, false, 500, false, 0);
        for (unsigned int i = 0; i < count; i++)
        {
            AUnit* unit = units[i].m_pUnit;
            if (unit == 0 || !unit->IsVisitor())
            {
                continue;
            }
            if (ride->GetTotalVisitorsInRideCount() >= maxOnRide)
            {
                break;
            }
            AVisitorInterface* visitor = static_cast<AVisitorInterface*>(unit);
            if (ride->IsUnitRescued(visitor) == true || visitor->IsUnitDead() || visitor->IsDying())
            {
                continue;
            }
            if (m_bScenario || visitor->IsOffRoad())
            {
                ride->RescueUnit(visitor);
                visitor->SetBeingRescued();
            }
        }
    }
    else
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0xB);
    }
}
