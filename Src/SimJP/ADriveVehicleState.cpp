// ADriveVehicleState: the state of driving a vehicle yourself.
#include "ADriveVehicleState.h"
#include "TNewDelete.h"
#include "AUnitVehicle.h"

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

bool ADriveVehicleState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (command == 3)
    {
        return true;
    }
    else if (command == 5)
    {
        static_cast<AUnitVehicle*>(m_pVehicle)->CmdRemoveUserControl();
        return AGameState::ProcessCommand(command, widget);
    }
    return AGameState::ProcessCommand(command, widget);
}
