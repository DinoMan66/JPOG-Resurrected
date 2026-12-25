// ACameraManager: the default camera, the saved camera and what the camera looks at.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ACameraManager.h"
#include "ACamera.h"
#include "ASaveData.h"
#include "ATarget.h"
#include "AWorldCamera.h"
#include "TSystem.h"

bool ACameraManager::SetDefaultCamera()
{
    ACamera* camera = m_pActiveCamera;
    if (!(camera->GetClass() == sm_poDefaultCamera->GetClass()))
    {
        if (camera)
        {
            sm_poDefaultCamera->CopyFromPrevious(*camera);
            DeleteCamera(camera);
            SetActiveCamera(0);
        }
        SetActiveCamera(sm_poDefaultCamera);
    }
    return true;
}

void ACameraManager::RequestTargetPosition(ATarget& target) const
{
    ACamera* camera = m_pActiveCamera;
    if (camera)
    {
        switch (camera->GetTargetSelectionType())
        {
        case 0:
        {
            Toshi::TVector3 position;
            camera->GetTargetPosition(position);
            target.SetTargetPoint(position);
            break;
        }
        case 1:
        {
            Toshi::TVector3 origin;
            Toshi::TVector3 direction;
            camera->GetTargetRay(origin, direction);
            target.SetTargetRay(origin, direction);
            break;
        }
        }
    }
}
