// AMiniGameState: the input while shooting.
#include "AMiniGameState.h"
#include "ASteer.h"
#include "AApplication.h"
#include "AScopeCamera.h"
#include "TInputInterface.h"

extern AApplication g_oTheApp;

bool AMiniGameState::ProcessInput_Shoot(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    g_oTheApp.GetKernel()->GetScheduler();
    AScopeCamera* camera = GetScopeCamera();
    if (camera)
    {
        switch (event->GetEventType())
        {
        case 4:
            if (event->GetDoodad() == 0x3000B)
            {
                DoScopeCameraMove(TransformMouseInput_MoveScopeCamera(event, inputMap), *camera, false);
                return true;
            }
            break;
        case 3:
            switch (event->GetDoodad())
            {
            case 0x10019:
            case 0x20001:
                DoScopeCameraMove(TransformStickInput_MoveScopeCamera(event, inputMap), *camera, false);
                return true;
            case 0x1001A:
                DoScopeCameraMove(TransformStickInput_MoveScopeCamera(event, inputMap), *camera, true);
                return true;
            }
            break;
        case 0:
        case 2:
            switch (event->GetDoodad())
            {
            case 0x1000D:
            case 0x1000F:
                return ProcessCommand(static_cast<AGUICommands::eSimJPCommandEnum>(0x46), 0);
            case 0x1000E:
            case 0x10010:
                return true;
            }
            break;
        }
    }
    return false;
}

// Zooming and moving the view through the scope
bool AMiniGameState::ProcessInput_View(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    AScopeCamera* camera = GetScopeCamera();
    if (camera == 0)
    {
        return false;
    }
    bool handled = false;
    int type = event->GetEventType();
    if (type == 4)
    {
        if (event->GetDoodad() == 0x3000B)
        {
            DoScopeCameraMove(TransformMouseInput_MoveScopeCamera(event, inputMap), *camera, true);
            handled = true;
        }
    }
    else if (type == 3)
    {
        switch (event->GetDoodad())
        {
        case 0x10019:
        case 0x20001:
            DoScopeCameraMove(TransformStickInput_MoveScopeCamera(event, inputMap), *camera, true);
            handled = true;
            break;
        case 0x1001A:
            DoScopeCameraZoom(-event->GetMagnitudeFloat(1), *camera);
            handled = true;
            break;
        }
    }
    else if (type == 0 || type == 2)
    {
        if (event->GetDoodad() == 0x30009)
        {
            if (event->GetEventType() == 0)
            {
                DoScopeCameraZoom(2.0f, *camera);
                handled = true;
            }
        }
        else if (event->GetDoodad() == 0x3000A)
        {
            if (event->GetEventType() == 0)
            {
                DoScopeCameraZoom(-2.0f, *camera);
                handled = true;
            }
        }
        else
        {
            handled = true;
            if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x25)))
            {
                DoScopeCameraZoom(1.0f, *camera);
            }
            else if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x26)))
            {
                DoScopeCameraZoom(-1.0f, *camera);
            }
            else
            {
                handled = false;
            }
            if (handled)
            {
                event->GetSource()->StartRepeat(event->GetDoodad(), 0.0f, 0.0f);
            }
        }
    }
    return handled;
}

bool AMiniGameState::ProcessInput_UserDriveVehicle(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    ASteer& steer = GetOwner()->GetSteer();
    bool handled = true;
    switch (event->GetEventType())
    {
    case 3:
        switch (event->GetDoodad())
        {
        case 0x1001A:
        {
            float rotation = event->GetMagnitudeFloat(0);
            float elevation = event->GetMagnitudeFloat(1);
            steer.Command_Elevate(elevation);
            steer.Command_Rotate(rotation);
            break;
        }
        case 0x10019:
        {
            Toshi::TVector2 movement(event->GetMagnitudeFloat(0), -event->GetMagnitudeFloat(1));
            steer.Command_Translate(movement);
            break;
        }
        default:
            handled = false;
            break;
        }
        break;
    case 0:
    case 2:
        switch (event->GetDoodad())
        {
        case 0x1000F:
            handled = ProcessCommand(static_cast<AGUICommands::eSimJPCommandEnum>(0x1B), 0);
            break;
        case 0x1000D:
            handled = ProcessCommand(static_cast<AGUICommands::eSimJPCommandEnum>(0x1C), 0);
            break;
        case 0x10010:
            handled = true;
            break;
        case 0x1000E:
            handled = true;
            break;
        default:
            handled = false;
            break;
        }
        break;
    default:
        handled = false;
        break;
    }
    return handled;
}
