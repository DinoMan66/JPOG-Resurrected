// AUnitHelicopter: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "TMath.h"
#include "AHelicopterSteer.h"
#include "AUnitHelicopter.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "APlayerInfo.h"

void AUnitHelicopter::GetFlyingCoordinate(Toshi::TVector3& position)
{
    position.y = -GetCopterSteer().GetFlyingHeight(position);
}

// The cost rises from below the helicopter
void AUnitHelicopter::ShowPlayerCost(int cost)
{
    Toshi::TVector3 position = m_pSteer->GetPosition();
    position.y -= 5.0f;
    AParkManager::GetPlayerInfo()->AddMoneyChange(position, -cost, false);
}
