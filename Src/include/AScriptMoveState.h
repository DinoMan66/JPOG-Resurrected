// AScriptMoveState (SimJP.exe): the state that records and plays scripted camera moves. Base classes are not declared yet, so the
// leading padding also covers their members.
#ifndef ASCRIPTMOVESTATE_H
#define ASCRIPTMOVESTATE_H
#include "TObject.h"

class ARootState;
class ADissolveState;
#include "AScriptMoveManager.h"

using Toshi::TClass;
using Toshi::TObject;

class AScriptMoveState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AScriptMoveState)

public:
    class AScriptMoveEvent
    {
    };

    Toshi::TEmitter<AScriptMoveState, AScriptMoveEvent>& GetScriptMoveEventEmitter();
    ADissolveState* GetNextDissolveState();
    bool IsPlaying() const;
    bool IsRecording() const;
    virtual bool ParentAllowed(ARootState& parent);

private:
    void SaveCurrentTransition();

private:
    /* 0x04 */ unsigned char m_unk04[0x5C];
    /* 0x60 */ Toshi::TEmitter<AScriptMoveState, AScriptMoveEvent> m_oScriptMoveEventEmitter;
    /* 0x6C */ unsigned char m_unk6C[4];
    /* 0x70 */ int m_eMoveMode;
    /* 0x74 */ ACameraMove::Transition* m_pCurrentTransition;
    /* 0x78 */ unsigned char m_unk78[0x20];
    /* 0x98 */ ADissolveState* m_pNextDissolveState;
};

#endif
