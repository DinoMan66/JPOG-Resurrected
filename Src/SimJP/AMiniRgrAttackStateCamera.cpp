// AMiniRgrAttackState: the end of a move of the camera.
#include "AMiniRgrAttackState.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "ACameraMoveStatus.h"
#include "AMiniGameFollowCamera.h"
#include "AParkManager.h"

// The camera of the new position takes over where the move ended
void AMiniRgrAttackState::StopCameraMove()
{
    if (m_eCameraPosition == 5)
    {
        m_pCameraMove->f511b70();
        AParkManager::GetParkManager()->Pause(false);
        m_pCameraMove->f511ba0();
        ACamera* camera = ACameraManager::GetCameraManager()->GetActiveCamera();
        Toshi::TVector3 position = camera->GetPosition();
        Toshi::TVector3 facing;
        camera->GetFacing(facing);
        SetCameraType(static_cast<CameraType>(0));
        SetCameraPos(m_eViewPosition);
        camera = ACameraManager::GetCameraManager()->GetActiveCamera();
        if (camera->IsExactly(AMiniGameFollowCamera::m_sClass))
        {
            AMiniGameFollowCamera* followCamera = static_cast<AMiniGameFollowCamera*>(camera);
            followCamera->SetDistance(followCamera->GetDesiredDist(), false);
            followCamera->SetPitch(m_fFollowAngleVertical, false);
            followCamera->SetFlag(static_cast<ACamera::FLAGS>(0), false);
            followCamera->SetFlag(static_cast<ACamera::FLAGS>(0x16), false);
            followCamera->SetFocalPoint(position + facing * followCamera->GetDesiredDist(), false);
            followCamera->SetFacing(facing);
            followCamera->ClearInterpolateFlag();
        }
        if (m_eStateAfterMove != 8)
        {
            SetState(m_eStateAfterMove);
            m_eStateAfterMove = static_cast<State>(8);
        }
    }
}
