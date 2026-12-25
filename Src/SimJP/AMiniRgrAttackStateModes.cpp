// AMiniRgrAttackState: the modes.
#include "AMiniRgrAttackState.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "AGUISystem.h"
#include "AMusicManager.h"
#include "AUnitHelicopterCommon.h"

bool AMiniRgrAttackState::IsValidMode(AMiniRgrAttackState::Mode mode)
{
    return IsUtilMode(mode) || IsShootMode(mode) || mode == 2;
}

bool AMiniRgrAttackState::OnCameraUpdate(ACameraMove::DynamicCameraTransition* transition, ACameraMove::DynamicCameraUpdateEvent* event)
{
    UpdateCamera(transition->GetCamera(), m_eViewPosition);
    return true;
}

void AMiniRgrAttackState::OnRemoval()
{
    m_oCopterListener.Disconnect();
    AGUISystem::GetGUISystem()->RemoveHudElement(&m_oModeHud);
    if (GetOwner())
    {
        GetCopter()->NotifyMiniGameFinished();
    }
    if (AMusicManager::GetInstance()->GetCurrentTrack() == 13 || AMusicManager::GetInstance()->GetCurrentTrack() == 14)
    {
        AMusicManager::GetInstance()->EndCurrentTrack();
    }
    AMiniGameState::OnRemoval();
}

extern AApplication g_oTheApp;

void AMiniRgrAttackState::SetCameraPos(CameraPosition position)
{
    switch (position)
    {
    case 0:
        m_fFollowAngleHorizontal = 0.0f;
        m_fFollowAngleVertical = ms_cfPosAboveVertAngle;
        m_unk50 = 15.0f;
        SetCameraType(static_cast<CameraType>(1));
        break;
    case 1:
        m_fFollowAngleHorizontal = 0.0f;
        m_fFollowAngleVertical = ms_cfPosBehindVertAngle;
        m_unk50 = 0.0f;
        SetCameraType(static_cast<CameraType>(1));
        break;
    case 2:
        SetCameraType(static_cast<CameraType>(2));
        break;
    case 3:
    {
        SetCameraType(static_cast<CameraType>(4));
        ACameraMove::Camera view;
        UpdateCamera(view, static_cast<CameraPosition>(3));
        ACamera* camera = g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera();
        camera->SetDistance(0.0f, false);
        camera->SetFocalPoint(view.GetPosition(), false);
        Toshi::TQuaternion facing;
        view.GetFacing(facing);
        camera->SetFacing(facing);
        break;
    }
    }
    m_unk910 = m_eCameraPosition;
    m_eCameraPosition = position;
}

void AMiniRgrAttackState::SetIsScenario(bool scenario)
{
    AMiniGameState::SetIsScenario(scenario);
    if (scenario)
    {
        static_cast<AUnitHelicopter*>(GetOwner())->SetFuelTankSize(-1.0f);
        SetModeAvailable(0, false);
        SetModeAvailable(3, false);
        SetModeAvailable(4, false);
        SetModeAvailable(5, false);
        SetModeAvailable(6, false);
        SetModeAvailable(7, false);
        SetModeAvailable(8, false);
        SetModeAvailable(9, false);
        SetModeAvailable(10, false);
        SetModeAvailable(1, true);
        SetModeAvailable(2, true);
    }
    else
    {
        static_cast<AUnitHelicopter*>(GetOwner())->SetDefaultFuelTankSize();
        for (int i = 0; i < NUM_MODES; i++)
        {
            SetModeAvailable(i, true);
        }
    }
}
