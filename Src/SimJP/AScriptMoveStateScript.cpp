// AScriptMoveState: recording and playing a camera move.
#include "AScriptMoveState.h"
#include "ACameraMove.h"
#include "ACameraMoveStatus.h"
#include "ADissolveState.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "TGUIScreen.h"

bool AScriptMoveState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    bool handled = false;
    switch (m_eMoveMode)
    {
    case SCRIPT_STATE_IDLE:
        handled = ProcessCommand_Idle(command);
        break;
    case SCRIPT_STATE_RECORDING:
        handled = ProcessCommand_Recording(command);
        break;
    case SCRIPT_STATE_FINISHED_RECORDING:
        handled = ProcessCommand_FinishedRecording(command);
        break;
    case SCRIPT_STATE_START_PLAYING:
    case SCRIPT_STATE_PLAYING:
        if (command == 4 || command == 5 || command == 6)
        {
            Stop();
            handled = true;
        }
        break;
    }
    if (!handled)
    {
        handled = AGameState::ProcessCommand(command, widget);
    }
    return handled;
}

bool AScriptMoveState::OnUpdate(float deltaTime)
{
    switch (m_eMoveMode)
    {
    case SCRIPT_STATE_START_PLAYING:
        m_pCameraMove->f50d8d0();
        m_pCameraMove->f511b80(m_pCurrentTransition, m_fPlayTime);
        SetState(SCRIPT_STATE_PLAYING);
        m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0));
        break;
    case SCRIPT_STATE_PLAYING:
        if (!m_pCameraMove->m_bRunning)
        {
            Stop();
        }
        break;
    case SCRIPT_STATE_FINISHED:
        RemoveSelf();
        return true;
    }
    return AScrollingState::OnUpdate(deltaTime);
}

void AScriptMoveState::OnActivate()
{
    if (!m_bDissolve)
    {
        AParkManager::GetParkManager()->Pause(true);
    }
    if (m_pCurrentTransition)
    {
        if (m_eMoveMode == SCRIPT_STATE_5)
        {
            SetState(SCRIPT_STATE_FINISHED_RECORDING);
        }
        else if (m_eMoveMode == SCRIPT_STATE_IDLE || m_eMoveMode == SCRIPT_STATE_PLAYING)
        {
            Play();
        }
    }
    AParkManager::GetParkManager()->SetTimeCritical(true);
    AScrollingState::OnActivate();
    AGUISystem::GetGUISystem()->GetScreen()->SetPointerVisible(false);
}

void AScriptMoveState::OnDeactivate()
{
    if (!m_bDissolve)
    {
        AParkManager::GetParkManager()->Pause(false);
    }
    switch (m_eMoveMode)
    {
    case SCRIPT_STATE_PLAYING:
        m_fPlayTime = m_pCameraMove->m_fTime;
        m_pCameraMove->f511ba0();
        AScriptMoveEvent event;
        event.m_iType = 1;
        m_oScriptMoveEventEmitter.Throw(&event);
        break;
    }
    AParkManager::GetParkManager()->SetTimeCritical(false);
    AScrollingState::OnDeactivate();
}

void AScriptMoveState::Play()
{
    AScriptMoveEvent event;
    event.m_iType = 0;
    m_oScriptMoveEventEmitter.Throw(&event);
    if (m_bRestart == true)
    {
        m_bRestart = false;
        if (m_pCurrentTransition->IsExactly(ACameraMove::HermiteTransition::m_sClass) == true)
        {
            m_iRecordMode = 1;
            DefineKey(true);
        }
    }
    SetState(SCRIPT_STATE_START_PLAYING);
    OnUpdate(0.0f);
}

bool __stdcall AScriptMoveState::OnDissolveEvent(AScriptMoveState* state, ADissolveState* dissolveState, ADissolveState::ADissolveEvent* event)
{
    if (event->m_iType == 1)
    {
        return state->OnDissolved(dissolveState, event);
    }
    if (event->m_iType == 2)
    {
        return state->OnDissolveFinished(dissolveState, event);
    }
    return true;
}

bool AScriptMoveState::ProcessCommand_Idle(AGUICommands::eSimJPCommandEnum command)
{
    switch (command)
    {
    case 5:
        SetState(SCRIPT_STATE_FINISHED);
        return true;
    case 0x66:
        StartRecording(static_cast<RecordMode>(0));
        return true;
    case 7:
        StartRecording(static_cast<RecordMode>(1));
        return true;
    }
    return false;
}

bool AScriptMoveState::ProcessCommand_Recording(AGUICommands::eSimJPCommandEnum command)
{
    switch (command)
    {
    case 0x11:
        StopRecording();
        return true;
    case 0x71:
        DefineKey(false);
        return true;
    }
    return false;
}

bool AScriptMoveState::ProcessCommand_FinishedRecording(AGUICommands::eSimJPCommandEnum command)
{
    switch (command)
    {
    case 4:
        SetState(SCRIPT_STATE_IDLE);
        return true;
    case 0x93:
        Play();
        return true;
    case 3:
        SaveCurrentTransition();
        SetState(SCRIPT_STATE_IDLE);
        return true;
    }
    return false;
}

bool AScriptMoveState::OnDissolveFinished(ADissolveState* dissolveState, ADissolveState::ADissolveEvent* event)
{
    if (m_bDissolve == true)
    {
        SetState(SCRIPT_STATE_FINISHED);
    }
    return true;
}

void AScriptMoveState::StopRecording()
{
    if (m_iNumKeys > 1)
    {
        SetState(SCRIPT_STATE_FINISHED_RECORDING);
    }
    else
    {
        SetState(SCRIPT_STATE_IDLE);
    }
}
