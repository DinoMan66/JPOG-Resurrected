// AMiniGameState: the input while shooting.
#include "AMiniGameState.h"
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