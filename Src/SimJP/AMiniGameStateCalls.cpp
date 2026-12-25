// AMiniGameState: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AMiniGameState.h"
#include "TNewDelete.h"
#include "ACameraManager.h"
#include "AScopeCamera.h"
#include "AMiniGameFollowCamera.h"
#include "AFreeCamera.h"
#include "AParkTime.h"
#include "AUnit.h"
#include "TMath.h"

void AMiniGameState::SetTimeLeft(float time)
{
    SetEndTime(GetCurTime() + time);
}

void AMiniGameState::SetState_View()
{
    SetCameraType(static_cast<CameraType>(2));
    GetScopeCamera();
    m_eState = static_cast<State>(6);
}

AUnitStaff* AMiniGameState::GetVehicle() const
{
    AUnit* owner = GetOwner();
    if (!(owner->m_uiUnitFlags & 0x4000))
        return 0;
    return reinterpret_cast<AUnitStaff*>(owner);
}
