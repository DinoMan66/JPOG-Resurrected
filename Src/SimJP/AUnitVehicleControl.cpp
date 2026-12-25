// AUnitVehicle: the order to move and the control by the user.
#include "AUnitVehicle.h"
#include "ASafariSteer.h"
#include "AVisComponent.h"
#include "AUnitBuilding.h"

float AUnitVehicle::GetAnalyserScore()
{
    return static_cast<AVisComponent*>(m_pOwnerComponent)->GetServiceQuality();
}

bool AUnitVehicle::IsOrderAllowed_Move()
{
    if (m_iInactiveReason == 0)
    {
        return false;
    }
    if (static_cast<ASafariSteer*>(m_pSteer)->IsSteerState(6) == true)
    {
        return true;
    }
    Toshi::TVector3 depotPosition = GetDepot()->GetSteer().GetPosition();
    Toshi::TVector3 position = m_pSteer->GetPosition();
    return Toshi::TVector3::DistanceSq(depotPosition, position) > 225.0f;
}

void AUnitVehicle::SetState_UserControlled()
{
    ASafariSteer* steer = static_cast<ASafariSteer*>(m_pSteer);
    steer->SetUserControlled(true);
    steer->StartSteer();
    if (!m_unk134)
    {
        steer->ResetFuel();
        m_unk134 = true;
    }
}
