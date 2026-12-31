// ACameraManager: the manager of the game cameras.
#include "ACameraManager.h"
#include "AApplication.h"
#include "ASaveData.h"
#include "AWorldCamera.h"
#include "TKernelInterface.h"
#include "TPString.h"
#include "TScheduler.h"
#include "TSystem.h"
#include "TNewDelete.h"
#include "ACamera.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ACameraManager)

ACamera* ACameraManager::GetActiveCamera() const
{
    return m_pActiveCamera;
}

bool ACameraManager::OnUpdate(float deltaTime)
{
    return TTask::OnUpdate(deltaTime);
}

void ACameraManager::SetActiveCamera(ACamera* camera)
{
    if (m_pActiveCamera && m_pActiveCamera->IsActive() == true)
    {
        m_pActiveCamera->Activate(false);
    }
    m_pActiveCamera = camera;
    if (m_pActiveCamera)
    {
        m_pActiveCamera->Activate(true);
    }
    SetMRUCamera(m_pActiveCamera);
}

bool ACameraManager::SetCameraType(const Toshi::TClass* cameraClass)
{
    ACamera* previous = m_pActiveCamera;
    if (previous->GetClass() == *cameraClass)
    {
        return true;
    }
    ACamera* camera = CreateCamera(cameraClass);
    if (camera)
    {
        if (previous)
        {
            camera->CopyFromPrevious(*previous);
            if (previous != sm_poDefaultCamera)
            {
                DeleteCamera(previous);
            }
            SetActiveCamera(0);
        }
        SetActiveCamera(camera);
        return true;
    }
    return false;
}

bool ACameraManager::Serialise(ASaveData& data)
{
    ACamera* camera = m_pActiveCamera;
    Toshi::TCString cameraType;
    if (camera)
    {
        cameraType = camera->GetClass().GetName();
    }
    Toshi::TPCString pooledType = Toshi::TSystem::GetCStringPool()->Get(cameraType);
    data.PutValue("CameraType", pooledType);
    if (camera)
    {
        data.f50d1a0(camera);
    }
    return true;
}

bool ACameraManager::Deserialise(ASaveData& data)
{
    bool result = true;
    Toshi::TPCString cameraType;
    data.GetValue("CameraType", cameraType);
    if (!cameraType->IsEmpty())
    {
        result = SetCameraType(Toshi::TClass::Find(Toshi::TCString(cameraType->GetString(0)).GetString(0), &ACamera::m_sClass));
        data.f50d110(m_pActiveCamera);
        SetCameraType(&AWorldCamera::m_sClass);
    }
    return result;
}

void ACameraManager::DeleteCamera(ACamera* camera)
{
    if (camera)
    {
        if (camera == m_pActiveCamera)
        {
            m_pActiveCamera = 0;
        }
        g_oTheApp.GetKernel()->GetScheduler()->GetTree()->Remove(*camera, false);
        delete camera;
    }
}

void ACameraManager::SetMRUCamera(ACamera* camera)
{
    if (camera)
    {
        Toshi::TNodeTree<Toshi::TTask>* tree = g_oTheApp.GetKernel()->GetScheduler()->GetTree();
        tree->Remove(*camera, false);
        tree->InsertFirst(this, camera);
    }
}
