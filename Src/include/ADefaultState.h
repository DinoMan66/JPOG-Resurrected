// ADefaultState (SimJP.exe): the state used while nothing else is going on.
#ifndef ADEFAULTSTATE_H
#define ADEFAULTSTATE_H
#include "TObject.h"

class AParkEvent;

class AParkEventSystem;

using Toshi::TClass;
using Toshi::TObject;

class ADefaultState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADefaultState)

public:
    static bool ms_bChangeCameraOnActivate;

    static void ChangeCameraOnActivate(bool change);

public:
    static bool __stdcall GetChangeCameraOnActivate();

private:
    void UpdateSelectedUnit();

private:
    static bool __stdcall OnParkEvent(ADefaultState*, AParkEventSystem*, AParkEvent*);
};

#endif
