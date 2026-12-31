// AMiniRgrAttackState: the input while the player flies the helicopter.
#include "AMiniRgrAttackState.h"
#include "AApplication.h"
#include "ASteer.h"
#include "AUnitHelicopterCommon.h"
#include "TInputInterface.h"

extern AApplication g_oTheApp;
extern const float g_8c4fdc;            // turns the movement of the scope camera into a rotation

bool AMiniRgrAttackState::ProcessInput_UserDriveVehicle(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    ASteer& steer = GetOwner()->GetSteer();
    bool result = false;
    bool handled;
    g_oTheApp.GetKernel()->GetScheduler();
    switch (event->GetEventType())
    {
    case 4:
        if (event->GetDoodad() != 0x3000B)
        {
            handled = false;
        }
        else
        {
            Toshi::TVector2 movement = TransformMouseInput_MoveScopeCamera(event, inputMap);
            GetCopter()->GetSteer().Command_Rotate(movement.x * g_8c4fdc);
            result = true;
            handled = true;
        }
        break;
    case 3:
        switch (event->GetDoodad())
        {
        case 0x10019:
        case 0x20001:
        {
            Toshi::TVector2 movement;
            movement.x = event->GetMagnitudeFloat(0);
            movement.y = -event->GetMagnitudeFloat(1);
            steer.Command_Translate(movement);
            result = true;
            handled = true;
            break;
        }
        case 0x1001A:
        {
            Toshi::TVector2 movement = TransformStickInput_MoveScopeCamera(event, inputMap);
            GetCopter()->GetSteer().Command_Rotate(movement.x * g_8c4fdc);
            result = true;
            handled = true;
            break;
        }
        default:
            handled = false;
            break;
        }
        break;
    case 0:
    case 2:
        result = true;
        if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x24)))
        {
            steer.Command_Rotate(1.0f);
        }
        else if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x23)))
        {
            steer.Command_Rotate(-1.0f);
        }
        else
        {
            result = false;
        }
        handled = result;
        if (handled)
        {
            event->GetSource()->StartRepeat(event->GetDoodad(), 0.0f, 0.0f);
        }
        break;
    default:
        handled = false;
        break;
    }
    if (!handled)
    {
        result = AMiniGameState::ProcessInput_UserDriveVehicle(event, inputMap);
    }
    return result;
}
