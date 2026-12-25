// AFrontEndDialogState (SimJP.exe): the front end state that shows a dialog.
#ifndef AFRONTENDDIALOGSTATE_H
#define AFRONTENDDIALOGSTATE_H
#include "ARootState.h"
#include "AFrontEndState.h"
#include "TObject.h"

class PGUIDialog;

using Toshi::TClass;
using Toshi::TObject;

class AFrontEndDialogState : public AFrontEndState
{
    TOSHI_DECLARE_CLASS(AFrontEndDialogState)

protected:
    bool GetQuitFlag();

protected:
    /* 0x48 */ PGUIDialog* m_pDialog;     // name: guess (the constructor stores AGUISystem::GetSkuDialog here)
    /* 0x4C */ bool m_bQuit;

public:
    virtual void OnRemoval();

public:
    virtual void OnDeactivate();

public:
    virtual bool OnUpdate(float deltaTime);

public:
    AFrontEndDialogState(const char* name);
    virtual ~AFrontEndDialogState();

protected:
    void SetQuitFlag(bool quit);
public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();
};

#endif
