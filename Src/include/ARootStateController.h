// ARootStateController (SimJP.exe): the owner of the application and game states.
#ifndef AROOTSTATECONTROLLER_H
#define AROOTSTATECONTROLLER_H
#include "TObject.h"
#include "TTask.h"
#include "ARootState.h"

class AGUIGameHUD;

class AToolbarHudElement;

using Toshi::TClass;
using Toshi::TObject;

class ARootStateController : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(ARootStateController)

public:
    void FlushUnitProxies();
    ARootStateController();
    virtual ~ARootStateController();

public:
    static ARootStateController* ms_pRootStateController;

    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) static ARootStateController* GetRootStateController()
    {
        return ms_pRootStateController;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AToolbarHudElement* GetToolbarHudElement()
    {
        return m_pToolbarHudElement;
    }
    ARootState* GetBaseAppState();
    ARootState& GetCurrentGameState();
    void ReturnToState(const Toshi::TClass& stateClass);
    void TransferControl(ARootState* state);
    void Render();

private:
    /* 0x24 */ ARootState* m_pBaseAppState;

public:
    ARootState* FindExistingState(const Toshi::TClass& type);
    /* 0x28 */ int m_iTransitionSound;
    /* 0x2C */ AToolbarHudElement* m_pToolbarHudElement;

public:
    void PlayTransitionSound(int sound);

public:
    AGUIGameHUD& GetCurrentHUDState();
public:
    virtual bool OnCreate();
    void SetupToolBarHUD();

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnDestroy();

public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    ARootState* GetState(const Toshi::TClass& stateClass);
};

#endif
