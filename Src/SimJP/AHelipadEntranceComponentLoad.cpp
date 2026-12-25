// AHelipadEntranceComponent: loading.
#include "AComponentClasses.h"
#include "AUnitStaff.h"
#include "ASaveData.h"
#include "AUnitManager.h"

extern AUnitManager* g_84c3e0;

bool AHelipadEntranceComponent::Deserialise(ASaveData& data)
{
    AParkEntranceComponent::Deserialise(data);
    g_84c3e0->DeserialiseUnitProxy(data, m_oHelicopter);
    return true;
}

void AHelipadEntranceComponent::StartArrival()
{
    AUnitStaff* helicopter = static_cast<AUnitStaff*>(AUnitManager::GetUnitManager()->CreateUnit("viscopt", Toshi::TVector3::VEC_ZERO, Toshi::TVector3::VEC_ZERO));
    m_oHelicopter = helicopter->m_oProxy;
    AUnit* depot = m_pOwner->m_pUnit;
    helicopter->SetDepot(depot);
    helicopter->CmdIncomingVisitors();
}
