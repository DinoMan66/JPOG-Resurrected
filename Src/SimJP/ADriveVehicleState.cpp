// ADriveVehicleState: the state of driving a vehicle yourself.
#include "ADriveVehicleState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADriveVehicleState)

AUnitStaff* ADriveVehicleState::GetVehicle()
{
    return m_pVehicle;
}

void ADriveVehicleState::OnDeactivate()
{
    AFollowState::OnDeactivate();
}

bool ADriveVehicleState::OnUpdate(float deltaTime)
{
    return AFollowState::OnUpdate(deltaTime);
}

ADriveVehicleState::~ADriveVehicleState()
{
}
