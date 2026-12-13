// AFrontEndSplashState (SimJP.exe): the splash screen.
#ifndef AFRONTENDSPLASHSTATE_H
#define AFRONTENDSPLASHSTATE_H
#include "TInputInterface.h"
#include "AFrontEndState.h"
#include "TObject.h"

class AInputMap;

using Toshi::TClass;
using Toshi::TObject;

class AFrontEndSplashState : public AFrontEndState
{
    TOSHI_DECLARE_CLASS(AFrontEndSplashState)

public:
    virtual bool ProcessLostInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map);

public:
    virtual ~AFrontEndSplashState();
};

#endif
