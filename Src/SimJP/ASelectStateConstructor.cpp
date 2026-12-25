// ASelectState: the constructor.
#include "ASelectState.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"

ASelectState::ASelectState(Toshi::TManagedPtr<AUnitProxy> unit)
    : AFollowState(unit), m_unk6C(0.0f), m_bUnk80(true)
{
    for (int i = 0; i < 4; i++)
    {
        m_apContextButtonOrders[i] = 0;
    }
    unit->GetUnit()->GetTypeInfo()->SetSelectedFlag();
}
