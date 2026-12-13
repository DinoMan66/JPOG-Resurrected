// AFloraPlacementState (SimJP.exe): the state in which the player plants trees.
#ifndef AFLORAPLACEMENTSTATE_H
#define AFLORAPLACEMENTSTATE_H
#include "AGameState.h"
#include "TObject.h"

extern bool g_84e550;

using Toshi::TClass;
using Toshi::TObject;

class AFloraPlacementState : public AGameState
{
    TOSHI_DECLARE_CLASS(AFloraPlacementState)

public:
    static void ResetPlacedFlag();

public:
    static bool __stdcall TreesPlaced();

public:
    virtual void OnRemoval();
};

#endif
