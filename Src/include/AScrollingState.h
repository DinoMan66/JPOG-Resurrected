// AScrollingState (SimJP.exe): a game state in which the camera can be scrolled.
#ifndef ASCROLLINGSTATE_H
#define ASCROLLINGSTATE_H
#include "AGameState.h"
#include "TObject.h"
#include "TVector.h"

class AInputMap;

using Toshi::TClass;
using Toshi::TObject;

class AScrollingState : public AGameState
{
    TOSHI_DECLARE_CLASS(AScrollingState)

public:
    void SetAllowRotate(bool allow);
    void SetAllowZoom(bool allow);
    void SetAllowTranslate(bool allow);
    void DisableLockToCenter();

private:
    /* 0x1C */ unsigned char m_unk1C[0x2C];
    /* 0x48 */ bool m_bAllowTranslate;
    /* 0x49 */ bool m_bAllowZoom;
    /* 0x4A */ bool m_bAllowRotate;
    /* 0x4B */ unsigned char m_unk4B[0x1];
    /* 0x4C */ Toshi::TVector3 m_oLockCenter;
    /* 0x58 */ float m_fLockDistance;
    /* 0x5C */ bool m_bLockToCenter;

public:
    void LockToCenter(const Toshi::TVector3& center, float distance);

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const*, AInputMap*);

public:
    AScrollingState();
    virtual ~AScrollingState();
};

#endif
