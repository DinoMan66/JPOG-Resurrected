// AFrontEndDialogState (SimJP.exe): the front end state that shows a dialog.
#ifndef AFRONTENDDIALOGSTATE_H
#define AFRONTENDDIALOGSTATE_H
#include "ARootState.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AFrontEndDialogState : public ARootState
{
    TOSHI_DECLARE_CLASS(AFrontEndDialogState)

protected:
    bool GetQuitFlag();

private:
    /* 0x1C */ unsigned char m_unk1C[0x30];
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
};

#endif
