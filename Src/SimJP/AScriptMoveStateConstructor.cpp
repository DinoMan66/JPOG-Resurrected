// AScriptMoveState: constructors, destructor and the end of a move. They are apart from the class factories in
// AScriptMoveState.cpp and from SetState, which the original calls out of line.
#include "AScriptMoveState.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "ACameraMove.h"
#include "ACameraMoveStatus.h"
#include "TInputInterface.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"

AScriptMoveState::AScriptMoveState()
    : m_oScriptMoveEventEmitter(this), m_pEndFrame(0), m_pCurrentTransition(0), m_unk78(0), m_bDissolve(false), m_bRestart(false),
      m_fPlayTime(0.0f), m_pNextDissolveState(0)
{
    m_pCameraMove = new ACameraMoveStatus;
    SetState(SCRIPT_STATE_IDLE);
}

AScriptMoveState::AScriptMoveState(ACameraMove::Transition* transition, bool restart, ARootState* nextState, float fadeOutTime,
                                   float holdTime, float fadeInTime)
    : m_oScriptMoveEventEmitter(this), m_pEndFrame(0), m_pCurrentTransition(transition), m_unk78(0), m_bDissolve(true),
      m_bRestart(restart), m_fPlayTime(0.0f)
{
    m_pCameraMove = new ACameraMoveStatus;
    m_pNextDissolveState = new ADissolveState(nextState, fadeOutTime, holdTime, fadeInTime);
    SetState(SCRIPT_STATE_IDLE);
}

AScriptMoveState::~AScriptMoveState()
{
    delete m_pCameraMove;
    m_pCameraMove = 0;
    if (!m_bDissolve)
    {
        delete m_pCurrentTransition;
        m_pCurrentTransition = 0;
    }
    delete m_pNextDissolveState;
    m_pNextDissolveState = 0;
    delete m_pEndFrame;
    m_pEndFrame = 0;
    delete m_unk78;
    m_unk78 = 0;
}

bool AScriptMoveState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    if (m_eMoveMode != SCRIPT_STATE_START_PLAYING && m_eMoveMode != SCRIPT_STATE_PLAYING)
    {
        return AScrollingState::ProcessInput(event, inputMap);
    }
    if (event->GetEventType() == 0 || event->GetEventType() == 2)
    {
        // while a move plays, the camera controls do nothing
        switch (event->GetDoodad())
        {
        case 0x10001:
        case 0x10002:
        case 0x10003:
        case 0x10004:
        case 0x10007:
        case 0x10008:
        case 0x10011:
        case 0x10012:
        case 0x10013:
        case 0x10014:
        case 0x10015:
        case 0x10016:
        case 0x10017:
        case 0x10018:
        case 0x1001B:
            return true;
        default:
            return AScrollingState::ProcessInput(event, inputMap);
        }
    }
    return true;
}

void AScriptMoveState::OnInsertion()
{
    if (m_pNextDissolveState != 0)
    {
        m_oDissolveListener.Connect(&m_pNextDissolveState->GetDissolveEventEmitter(), this, OnDissolveEvent, 0);
    }
    AGameState::OnInsertion();
    m_oFeatureLock.f53aae0();
}

void AScriptMoveState::OnRemoval()
{
    m_oFeatureLock.f53a960();
    AGameState::OnRemoval();
}

// Ends a move: the picture dissolves to the park as the last frame of the move shows it.
void AScriptMoveState::Stop()
{
    m_pCameraMove->f511b70();
    m_pCameraMove->f511ba0();
    SetState(SCRIPT_STATE_5);
    m_fPlayTime = 0.0f;

    ACamera* camera = ACameraManager::GetCameraManager()->GetActiveCamera();
    camera->SetFocalPoint(camera->GetPosition(), false);
    camera->SetDistance(0.0f, false);
    camera->StopAllInterpolations();

    m_pEndFrame = new ACameraMove::Camera;
    m_pCurrentTransition->GetEndFrame(*m_pEndFrame);

    AScriptMoveEvent event;
    event.m_iType = 2;
    m_oScriptMoveEventEmitter.Throw(&event);
    if (!m_bDissolve)
    {
        m_pNextDissolveState = new ADissolveState(0, 1.0f, 0.75f, 1.0f);
        m_oDissolveListener.Connect(&m_pNextDissolveState->GetDissolveEventEmitter(), this, OnDissolveEvent, 0);
    }
    TransferControl(m_pNextDissolveState);
    m_pNextDissolveState = 0;
}

// The screen is black: the world camera takes over where the move ended.
bool AScriptMoveState::OnDissolved(ADissolveState* dissolveState, ADissolveState::ADissolveEvent* event)
{
    ACameraManager* cameraManager = ACameraManager::GetCameraManager();
    cameraManager->SetCameraType(Toshi::TCString("AWorldCamera"));
    ACamera* camera = cameraManager->GetActiveCamera();
    camera->SetFocalPoint(m_pEndFrame->GetPosition(), false);
    Toshi::TQuaternion facing;
    m_pEndFrame->GetFacing(facing);
    camera->SetFacing(facing);
    camera->SetDistance((camera->ConstMaxDistance() + camera->ConstMinDistance()) * 0.5f, false);
    delete m_pEndFrame;
    m_pEndFrame = 0;
    return true;
}
