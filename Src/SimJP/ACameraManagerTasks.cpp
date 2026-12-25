// ACameraManager: making camera tasks.
#include "ACameraManager.h"
#include "ACamera.h"
#include "AApplication.h"
#include "TScheduler.h"

extern AApplication g_oTheApp;

ACamera* ACameraManager::CreateCamera(const Toshi::TClass* cameraClass)
{
    ACamera* camera = static_cast<ACamera*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(*cameraClass, this));
    if (camera->Create() == true)
    {
        camera->Activate(false);
    }
    else
    {
        camera = 0;
    }
    return camera;
}
