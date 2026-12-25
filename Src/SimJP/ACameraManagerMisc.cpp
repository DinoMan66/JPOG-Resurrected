// ACameraManager: the first camera.
#include "ACameraManager.h"
#include "ACamera.h"
#include "ADebugCamera.h"
#include "TKernelInterface.h"
#include "TScheduler.h"
#include "AApplication.h"

extern AApplication g_oTheApp;

bool ACameraManager::OnCreate()
{
    sm_poDefaultCamera = CreateCamera(&ADebugCamera::m_sClass);
    SetActiveCamera(sm_poDefaultCamera);
    return Toshi::TTask::OnCreate();
}

void ACameraManager::OnDeactivate()
{
    if (m_pActiveCamera)
    {
        m_pActiveCamera->Activate(false);
    }
    Toshi::TTask::OnDeactivate();
}

bool ACameraManager::SetCameraType(const Toshi::TCString& type)
{
    return SetCameraType(Toshi::TClass::Find(type.GetString(0), &ACamera::m_sClass));
}
