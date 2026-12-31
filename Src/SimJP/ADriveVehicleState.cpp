// ADriveVehicleState: the state of driving a vehicle yourself.
#include "ADriveVehicleState.h"
#include "TNewDelete.h"
#include "AUnitVehicle.h"
#include "AFollowCamera.h"
#include "ACameraManager.h"
#include "TMath.h"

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

void ADriveVehicleState::OnActivate()
{
    AFollowState::OnActivate();
    if (!m_pVehicle->CmdRequestUserControl())
    {
        RemoveSelf();
        return;
    }
    AFollowCamera* camera = static_cast<AFollowCamera*>(ACameraManager::GetCameraManager()->GetActiveCamera());
    camera->LockHorizAngle(-Toshi::TMath::PI * 0.2f, Toshi::TMath::PI * 0.2f, false);
    camera->LockVertAngle(0.0f, 0.0f);
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
}
