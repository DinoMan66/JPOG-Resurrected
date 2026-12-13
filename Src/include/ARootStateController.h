// ARootStateController (SimJP.exe): the owner of the application and game states.
#ifndef AROOTSTATECONTROLLER_H
#define AROOTSTATECONTROLLER_H
#include "TObject.h"
#include "ARootState.h"

class AGUIGameHUD;

class AToolbarHudElement;

using Toshi::TClass;
using Toshi::TObject;

class ARootStateController : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARootStateController)

public:
    static ARootStateController* ms_pRootStateController;

    static ARootStateController* GetRootStateController();
    AToolbarHudElement* GetToolbarHudElement();
    ARootState* GetBaseAppState();
    ARootState& GetCurrentGameState();

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ ARootState* m_pBaseAppState;
    /* 0x28 */ int m_iTransitionSound;
    /* 0x2C */ AToolbarHudElement* m_pToolbarHudElement;

public:
    void PlayTransitionSound(int sound);

public:
    AGUIGameHUD& GetCurrentHUDState();
};

#endif
