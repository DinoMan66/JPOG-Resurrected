// AScriptMoveState (SimJP.exe): the state that records and plays scripted camera moves. Base classes are not declared yet, so the
// leading padding also covers their members.
#ifndef ASCRIPTMOVESTATE_H
#define ASCRIPTMOVESTATE_H
#include "AScrollingState.h"
#include "TObject.h"
#include "ADissolveState.h"
#include "AFeatureLock.h"

class ARootState;
class ADissolveState;
#include "AScriptMoveManager.h"

using Toshi::TClass;
using Toshi::TObject;

struct ACameraMoveStatus;
namespace ACameraMove
{
class Camera;
}

class AScriptMoveState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(AScriptMoveState)

public:
    virtual void ProcessControllerLoss(Toshi::TInputDevice* device);

public:
    AScriptMoveState();
    AScriptMoveState(ACameraMove::Transition* transition, bool restart, ARootState* nextState, float fadeOutTime, float holdTime,
                     float fadeInTime);
    virtual ~AScriptMoveState();

public:
    class AScriptMoveEvent
    {
    public:
        int m_iType;                        // 0 when the move starts, 1 when it ends
    };
    enum RecordMode { };
    // name: from the ProcessCommand_ functions; the others by what OnUpdate does
    enum ScriptState
    {
        SCRIPT_STATE_IDLE,
        SCRIPT_STATE_RECORDING,
        SCRIPT_STATE_FINISHED_RECORDING,
        SCRIPT_STATE_START_PLAYING,
        SCRIPT_STATE_PLAYING,
        SCRIPT_STATE_5,
        SCRIPT_STATE_FINISHED
    };

    __declspec(dllexport) Toshi::TEmitter<AScriptMoveState, AScriptMoveEvent>& GetScriptMoveEventEmitter()
    {
        return m_oScriptMoveEventEmitter;
    }
    __declspec(dllexport) ADissolveState* GetNextDissolveState()
    {
        return m_pNextDissolveState;
    }
    __declspec(dllexport) bool IsPlaying() const
    {
        return m_eMoveMode == 4;
    }
    __declspec(dllexport) bool IsRecording() const
    {
        return m_eMoveMode == 1;
    }
    virtual bool ParentAllowed(ARootState& parent);

private:
    void SaveCurrentTransition();
    void SetHUDMessage(const Toshi::TWString& message);

private:
    /* 0x60 */ Toshi::TEmitter<AScriptMoveState, AScriptMoveEvent> m_oScriptMoveEventEmitter;
    /* 0x6C */ ACameraMove::Camera* m_pEndFrame;           // name: caller (Stop)
    /* 0x70 */ int m_eMoveMode;
    /* 0x74 */ ACameraMove::Transition* m_pCurrentTransition;
    /* 0x78 */ ACameraMove::Transition* m_unk78;
    /* 0x7C */ ACameraMoveStatus* m_pCameraMove;
    /* 0x80 */ bool m_bDissolve;                          // name: caller (OnDissolveFinished)
    /* 0x81 */ unsigned char m_unk81[0x3];
    /* 0x84 */ int m_iRecordMode;                         // name: guess (StartRecording)
    /* 0x88 */ int m_iNumKeys;                            // name: caller (StopRecording)
    /* 0x8C */ unsigned char m_unk8C[0x4];
    /* 0x90 */ bool m_bRestart;                           // name: caller (Play)
    /* 0x91 */ unsigned char m_unk91[0x3];
    /* 0x94 */ float m_fPlayTime;                         // name: caller (OnDeactivate keeps the time)
    /* 0x98 */ ADissolveState* m_pNextDissolveState;
    /* 0x9C */ Toshi::TListener<AScriptMoveState, ADissolveState, ADissolveState::ADissolveEvent> m_oDissolveListener;
    /* 0xB0 */ AFeatureLock m_oFeatureLock;
public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

public:
    void StartRecording(RecordMode const &);
    void Stop();
    bool OnDissolved(ADissolveState *, ADissolveState::ADissolveEvent *);

private:
    void SetState(ScriptState const &);
    void DefineKey(bool);

public:
    void Play();
    static bool __stdcall OnDissolveEvent(AScriptMoveState *, ADissolveState *, ADissolveState::ADissolveEvent *);
    bool OnDissolveFinished(ADissolveState *, ADissolveState::ADissolveEvent *);
    void StopRecording();

private:
    bool ProcessCommand_Idle(AGUICommands::eSimJPCommandEnum);
    bool ProcessCommand_Recording(AGUICommands::eSimJPCommandEnum);
    bool ProcessCommand_FinishedRecording(AGUICommands::eSimJPCommandEnum);
};

#endif
