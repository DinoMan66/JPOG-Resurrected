// ACameraManager::GetCameraManager (SimJP.exe): the camera manager of the running application.
#include "AGUISystem.h"
#include "ACameraManager.h"

ACameraManager* __stdcall ACameraManager::GetCameraManager()
{
    return g_oApplication.GetRootTask()->GetCameraManager();
}
