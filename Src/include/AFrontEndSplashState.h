// AFrontEndSplashState (SimJP.exe): the splash screen.
#ifndef AFRONTENDSPLASHSTATE_H
#define AFRONTENDSPLASHSTATE_H
#include "TInputInterface.h"
#include "AFrontEndState.h"
#include "TObject.h"

class AInputMap;

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) AFrontEndSplashState : public AFrontEndState
{
    TOSHI_DECLARE_CLASS(AFrontEndSplashState)

public:
    AFrontEndSplashState(bool unk = true, float unk2 = 0.0f);   // CreateObject passes true and 0

public:
    virtual bool ProcessLostInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map);

public:
    virtual ~AFrontEndSplashState();

private:
    /* 0x48 */ float m_unk48;
    /* 0x4C */ float m_unk4C;
    /* 0x50 */ bool m_unk50;
    /* 0x51 */ bool m_unk51;
    /* 0x54 */ float m_unk54;
    /* 0x58 */ float m_unk58;
    /* 0x5C */ bool m_unk5C;
    /* 0x60 */ int m_unk60;
    /* 0x64 */ bool m_bShowLicence;              // name: string (OnInsertion loads "bkg_Lic_pc.tml" when it is set)
    /* 0x68 */ int m_unk68;
    /* 0x6C */ float m_unk6C;
    /* 0x70 */ bool m_unk70;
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
};

#endif
