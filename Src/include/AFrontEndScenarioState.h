// AFrontEndScenarioState (SimJP.exe): the front end screen that picks a scenario.
#ifndef AFRONTENDSCENARIOSTATE_H
#define AFRONTENDSCENARIOSTATE_H
#include "AFrontEndDialogState.h"
#include "TObject.h"

extern bool g_84b480;

using Toshi::TClass;
using Toshi::TObject;

class AFrontEndScenarioState : public AFrontEndDialogState
{
    TOSHI_DECLARE_CLASS(AFrontEndScenarioState)

public:
    static void SetMissionMode(bool enable);
    virtual void Render();

public:
    virtual void OnDeactivate();

public:
    virtual void OnRemoval();

public:
    virtual bool OnUpdate(float deltaTime);
};

#endif
