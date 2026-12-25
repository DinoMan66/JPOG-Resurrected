// ADriveVehicleState: the constructor.
#include "ADriveVehicleState.h"
#include "AUnitManager.h"
#include "AUnitStaff.h"

ADriveVehicleState::ADriveVehicleState(Toshi::TManagedPtr<AUnitProxy> unit)
    : AFollowState(unit)
{
    m_pVehicle = static_cast<AUnitStaff*>(unit->GetUnit());
}
