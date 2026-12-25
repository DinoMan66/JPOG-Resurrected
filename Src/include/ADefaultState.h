// ADefaultState (SimJP.exe): the state used while nothing else is going on.
#ifndef ADEFAULTSTATE_H
#define ADEFAULTSTATE_H
#include "AScrollingState.h"
#include "TObject.h"

class AParkEvent;

class AParkEventSystem;

using Toshi::TClass;
using Toshi::TObject;

class AUnitProxy;

class ADefaultState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(ADefaultState)

public:
    ADefaultState();
    virtual ~ADefaultState();

public:
    static bool sm_bChangeCameraOnActivate;

    static void ChangeCameraOnActivate(bool change);

public:
    static bool __stdcall GetChangeCameraOnActivate();

private:
    void UpdateSelectedUnit();

private:
    static bool __stdcall OnParkEvent(ADefaultState*, AParkEventSystem*, AParkEvent*);

private:
    /* 0x60 */ float m_unk60;
    /* 0x64 */ float m_unk64;
    /* 0x68 */ Toshi::TListener<ADefaultState, AParkEventSystem, AParkEvent> m_oFolderListener;    // names: guess (OnActivate connects both)
    /* 0x7C */ Toshi::TListener<ADefaultState, AParkEventSystem, AParkEvent> m_oEventListener;
    /* 0x90 */ const Toshi::TClass* m_pWorldCameraClass;       // names: caller (OnInsertion looks them up)
    /* 0x94 */ const Toshi::TClass* m_pFollowCameraClass;
    /* 0x98 */ bool m_bHUDVisible;                             // names: caller (OnDeactivate)
    /* 0x99 */ bool m_bShowHUDAfterwards;
    /* 0x9C */ Toshi::TManagedPtr<AUnitProxy> m_oPreviousUnit; // name: guess
    /* 0xA0 */ Toshi::TManagedPtr<AUnitProxy> m_oSelectedUnit; // name: caller (OnActivate fills it from AUnitSelection)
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
    virtual void FlushUnitProxy();
};

#endif
