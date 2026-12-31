// ADissolveState (SimJP.exe): the state that fades the screen between two others.
#ifndef ADISSOLVESTATE_H
#define ADISSOLVESTATE_H
#include "ARootState.h"
#include "TObject.h"
#include "TInputInterface.h"
#include "AFeatureLock.h"
class AInputMap;

namespace Toshi
{
class TInputDevice;
class TGUIScreen;
class TGUIScreenPaintEvent;
}
class ARootState;

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) ADissolveState : public ARootState
{
    TOSHI_DECLARE_CLASS(ADissolveState)

public:
    virtual ~ADissolveState();

public:
    class ADissolveEvent
    {
    public:
        int m_iType;                        // 2 when the dissolve has finished (AMission::OnDissolveEnd)
    };

    ADissolveState(ARootState* nextState = 0, float fadeOutTime = 1.0f, float holdTime = 0.75f, float fadeInTime = 1.0f);
    virtual bool ParentAllowed(ARootState& parent);
    static bool __stdcall OnGUIPaintHandler(ADissolveState* state, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event);
    Toshi::TEmitter<ADissolveState, ADissolveEvent>& GetDissolveEventEmitter()
    {
        return m_oDissolveEventEmitter;
    }
    virtual void ProcessControllerLoss(Toshi::TInputDevice* device);

private:
    /* 0x48 */ ARootState* m_pNextState;          // name: caller (the constructor)
    /* 0x4C */ float m_fFadeOutTime;              // names: guess, from the default arguments of the constructor
    /* 0x50 */ float m_fHoldTime;
    /* 0x54 */ float m_fFadeInTime;
    /* 0x58 */ float m_fUnk58;
    /* 0x5C */ bool m_unk5C;
    /* 0x5D */ bool m_bControllerLost;
    /* 0x5E */ AFeatureLock m_oFeatureLock;
    /* 0x66 */ unsigned char m_unk66[0x2];
    /* 0x68 */ Toshi::TListener<ADissolveState, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> m_oPaintListener;
    /* 0x7C */ Toshi::TEmitter<ADissolveState, ADissolveEvent> m_oDissolveEventEmitter;

public:
    virtual bool ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap);
public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

    // virtual functions in the original vtable order
public:
    virtual bool OnGUIPaint(Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event);
};

#endif
